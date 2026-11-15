/*
 * halm/platform/bouffalo/bl602/pin_int.c
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/platform/bouffalo/bl602/pin_defs.h>
#include <halm/platform/bouffalo/pin_int.h>
#include <halm/platform/platform_defs.h>
#include <xcore/accel.h>
#include <assert.h>
#include <stddef.h>
/*----------------------------------------------------------------------------*/
struct PinIntHandler
{
  struct Entity base;
  struct PinInt *interrupts[28];
};
/*----------------------------------------------------------------------------*/
static void disableInterrupt(const struct PinInt *);
static void enableInterrupt(const struct PinInt *);
static inline uint8_t eventToTriggerMode(enum InputEvent);
/*----------------------------------------------------------------------------*/
static enum Result pinIntHandlerAttach(struct PinInt *, uint8_t);
static enum Result pinIntHandlerInit(void *, const void *);

#ifndef CONFIG_PLATFORM_BOUFFALO_PININT_NO_DEINIT
static void pinIntHandlerDetach(const struct PinInt *);
#endif
/*----------------------------------------------------------------------------*/
static enum Result pinIntInit(void *, const void *);
static void pinIntEnable(void *);
static void pinIntDisable(void *);
static void pinIntSetCallback(void *, void (*)(void *), void *);

#ifndef CONFIG_PLATFORM_BOUFFALO_PININT_NO_DEINIT
static void pinIntDeinit(void *);
#else
#  define pinIntDeinit deletedDestructorTrap
#endif
/*----------------------------------------------------------------------------*/
static const struct EntityClass * const PinIntHandler =
    &(const struct EntityClass){
    .size = sizeof(struct PinIntHandler),
    .init = pinIntHandlerInit,
    .deinit = deletedDestructorTrap
};

const struct InterruptClass * const PinInt = &(const struct InterruptClass){
    .size = sizeof(struct PinInt),
    .init = pinIntInit,
    .deinit = pinIntDeinit,

    .enable = pinIntEnable,
    .disable = pinIntDisable,
    .setCallback = pinIntSetCallback
};
/*----------------------------------------------------------------------------*/
static struct PinIntHandler *handler = nullptr;
/*----------------------------------------------------------------------------*/
static void disableInterrupt(const struct PinInt *interrupt)
{
  BL_GLB->GPIO_INT_MASK1 |= interrupt->mask;
}
/*----------------------------------------------------------------------------*/
static void enableInterrupt(const struct PinInt *interrupt)
{
  unsigned int timeout = INTERRUPT_CLEAR_TIMEOUT;

  /* Assert the clear enable for the pending interrupt flag */
  BL_GLB->GPIO_INT_CLR1 |= interrupt->mask;

  while ((BL_GLB->GPIO_INT_STAT1 & interrupt->mask) != 0 && timeout > 0)
    --timeout;

  /* Release the clear enable */
  BL_GLB->GPIO_INT_CLR1 &= ~interrupt->mask;

  BL_GLB->GPIO_INT_MASK1 &= ~interrupt->mask;
}
/*----------------------------------------------------------------------------*/
static inline uint8_t eventToTriggerMode(enum InputEvent event)
{
  static uint8_t const triggerModeMap[] = {
      [INPUT_RISING]  = GPIO_INT_MODE_POS_PULSE,
      [INPUT_FALLING] = GPIO_INT_MODE_NEG_PULSE,
      [INPUT_HIGH]    = GPIO_INT_MODE_POS_LEVEL,
      [INPUT_LOW]     = GPIO_INT_MODE_NEG_LEVEL
  };

  assert(event < ARRAY_SIZE(triggerModeMap));
  return triggerModeMap[event];
}
/*----------------------------------------------------------------------------*/
[[gnu::interrupt]] void GPIO_INT0_ISR(void)
{
  assert(handler != nullptr);

  struct PinInt ** const interrupts = handler->interrupts;
  uint32_t state = BL_GLB->GPIO_INT_STAT1;

  while (state)
  {
    const unsigned int index = 31 - countLeadingZeros32(state);
    const uint32_t mask = 1UL << index;
    struct PinInt * const interrupt = interrupts[index];
    unsigned int timeout = INTERRUPT_CLEAR_TIMEOUT;

    /* Assert the clear enable for the pending pin */
    BL_GLB->GPIO_INT_CLR1 |= mask;

    /* Wait for the status flag to be cleared */
    while ((BL_GLB->GPIO_INT_STAT1 & mask) != 0 && timeout > 0)
      --timeout;

    /* Release the clear enable */
    BL_GLB->GPIO_INT_CLR1 &= ~mask;

    if (interrupt != nullptr)
    {
      if (interrupt->enabled && interrupt->callback != nullptr)
        interrupt->callback(interrupt->callbackArgument);
    }

    state -= mask;
  }
}
/*----------------------------------------------------------------------------*/
static enum Result pinIntHandlerAttach(struct PinInt *interrupt, uint8_t pin)
{
  if (handler == nullptr)
  {
    handler = init(PinIntHandler, nullptr);
    irqEnable(GPIO_INT0_IRQ);
  }
  assert(handler != nullptr);

  if (handler->interrupts[pin] == nullptr)
  {
    handler->interrupts[pin] = interrupt;
    return E_OK;
  }
  else
    return E_BUSY;
}
/*----------------------------------------------------------------------------*/
#ifndef CONFIG_PLATFORM_BOUFFALO_PININT_NO_DEINIT
static void pinIntHandlerDetach(const struct PinInt *interrupt)
{
  assert(handler->interrupts[interrupt->pin] == interrupt);
  handler->interrupts[interrupt->pin] = nullptr;
}
#endif
/*----------------------------------------------------------------------------*/
static enum Result pinIntHandlerInit(void *object, const void *)
{
  struct PinIntHandler * const instance = object;

  for (size_t index = 0; index < ARRAY_SIZE(instance->interrupts); ++index)
    instance->interrupts[index] = nullptr;

  return E_OK;
}
/*----------------------------------------------------------------------------*/
static enum Result pinIntInit(void *object, const void *configBase)
{
  const struct PinIntConfig * const config = configBase;
  assert(config != nullptr);
  assert(config->event != INPUT_TOGGLE);

  const struct Pin input = pinInit(config->pin);
  assert(pinValid(input));

  struct PinInt * const interrupt = object;

  /* Try to register pin interrupt in the interrupt handler */
  const enum Result res = pinIntHandlerAttach(interrupt, input.number);
  if (res != E_OK)
    return res;

  interrupt->callback = nullptr;
  interrupt->callbackArgument = nullptr;
  interrupt->mask = 1UL << input.number;
  interrupt->pin = input.number;
  interrupt->enabled = false;

  /* Configure the interrupt trigger mode, one register per 10-pin group */
  const unsigned int group = input.number / 10;
  const unsigned int offset = 3 * (input.number - 10 * group);
  volatile uint32_t * const mode = &BL_GLB->GPIO_INT_MODE_SET[group];
  uint32_t value = *mode;

  value &= ~(GPIO_INT_MODE_MASK << offset);
  value |= (GPIO_INT_MODE_TRIGGER(eventToTriggerMode(config->event))
      | GPIO_INT_MODE_CTRL) << offset;
  *mode = value;

  /* Set interrupt priority and keep the interrupt masked */
  irqSetPriority(GPIO_INT0_IRQ, config->priority);
  disableInterrupt(interrupt);

  /* Configure the pin */
  pinInput(input);
  pinSetPull(input, config->pull);

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifndef CONFIG_PLATFORM_BOUFFALO_PININT_NO_DEINIT
static void pinIntDeinit(void *object)
{
  disableInterrupt(object);
  pinIntHandlerDetach(object);
}
#endif
/*----------------------------------------------------------------------------*/
static void pinIntEnable(void *object)
{
  struct PinInt * const interrupt = object;

  interrupt->enabled = true;

  if (interrupt->callback != nullptr)
    enableInterrupt(interrupt);
}
/*----------------------------------------------------------------------------*/
static void pinIntDisable(void *object)
{
  struct PinInt * const interrupt = object;

  interrupt->enabled = false;
  disableInterrupt(interrupt);
}
/*----------------------------------------------------------------------------*/
static void pinIntSetCallback(void *object, void (*callback)(void *),
    void *argument)
{
  struct PinInt * const interrupt = object;

  interrupt->callbackArgument = argument;
  interrupt->callback = callback;

  if (interrupt->enabled && interrupt->callback != nullptr)
    enableInterrupt(interrupt);
  else
    disableInterrupt(interrupt);
}
