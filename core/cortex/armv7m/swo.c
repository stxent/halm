/*
 * swo.c
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/clock.h>
#include <halm/core/core_defs.h>
#include <halm/core/cortex/armv7m/swo_defs.h>
#include <halm/core/cortex/swo.h>
#include <xcore/memory.h>
#include <assert.h>
#include <string.h>
/*----------------------------------------------------------------------------*/
static bool computePrescaler(uint32_t, uint32_t *);
static bool setInstance(struct Swo *);
/*----------------------------------------------------------------------------*/
static enum Result swoInit(void *, const void *);
static enum Result swoGetParam(void *, int, void *);
static enum Result swoSetParam(void *, int, const void *);
static size_t swoWrite(void *, const void *, size_t);

#ifndef CONFIG_CORE_CORTEX_SWO_NO_DEINIT
static void swoDeinit(void *);
#else
#  define swoDeinit deletedDestructorTrap
#endif
/*----------------------------------------------------------------------------*/
extern void traceOutputEnable(void);
/*----------------------------------------------------------------------------*/
const struct InterfaceClass * const Swo = &(const struct InterfaceClass){
    .size = sizeof(struct Swo),
    .init = swoInit,
    .deinit = swoDeinit,

    .setCallback = nullptr,
    .getParam = swoGetParam,
    .setParam = swoSetParam,
    .read = nullptr,
    .write = swoWrite
};
/*----------------------------------------------------------------------------*/
extern const struct ClockClass * const MainClock;
static struct Swo *instance = nullptr;
/*----------------------------------------------------------------------------*/
[[gnu::weak]] void traceOutputEnable(void)
{
}
/*----------------------------------------------------------------------------*/
static bool computePrescaler(uint32_t rate, uint32_t *prescaler)
{
  const uint32_t frequency = clockFrequency(MainClock);

  if (frequency == 0 || rate == 0)
    return false;

  const uint32_t divider = frequency / rate;

  if (divider > 0 && divider <= (ACPR_PRESCALER_MASK + 1))
  {
    *prescaler = divider - 1;
    return true;
  }
  else
    return false;
}
/*----------------------------------------------------------------------------*/
static bool setInstance(struct Swo *object)
{
  if (instance == nullptr)
  {
    instance = object;
    return true;
  }
  else
    return false;
}
/*----------------------------------------------------------------------------*/
static enum Result swoInit(void *object, const void *configBase)
{
  const struct SwoConfig * const config = configBase;
  assert(config != nullptr);

  struct Swo * const interface = object;
  uint32_t prescaler = 0;

  if (!computePrescaler(config->rate, &prescaler))
    return E_VALUE;

  if (!setInstance(interface))
    return E_BUSY;

  interface->rate = config->rate;

  /* Enable access to the debug and trace units */
  SCB->DEMCR |= DEMCR_TRCENA;

  /* Enable device-specific logic that routes the SWO signal out of the chip */
  traceOutputEnable();

  /* Configure the TPIU for the asynchronous NRZ output */
  TPIU->LAR = LAR_UNLOCK;
  TPIU->SPPR = SPPR_PROTOCOL(PROTOCOL_NRZ);
  TPIU->ACPR = ACPR_PRESCALER(prescaler);
  TPIU->FFCR = FFCR_ENFTZ;

  /*
   * Configure the ITM, enable stimulus port 0 and start trace generation
   * after the privilege and enable registers are set.
   */
  ITM->LAR = LAR_UNLOCK;
  ITM->TCR = 0;
  ITM->TPR = TPR_PRIVMASK(0);
  ITM->TER = TER_PORT;
  ITM->TCR = TCR_ITMENA | TCR_TRACEBUSID(1);

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifndef CONFIG_CORE_CORTEX_SWO_NO_DEINIT
static void swoDeinit(void *)
{
  /*
   * Stop trace generation and disable all stimulus ports. The trace unit
   * access bit in DEMCR is left untouched for the debugger.
   */
  ITM->TER = 0;
  ITM->TCR = TCR_TERPRST;

  instance = nullptr;
}
#endif
/*----------------------------------------------------------------------------*/
static enum Result swoGetParam(void *object, int parameter, void *data)
{
  const struct Swo * const interface = object;

  switch ((enum IfParameter)parameter)
  {
    case IF_RATE:
      *(uint32_t *)data = interface->rate;
      return E_OK;

    default:
      return E_INVALID;
  }
}
/*----------------------------------------------------------------------------*/
static enum Result swoSetParam(void *object, int parameter, const void *data)
{
  struct Swo * const interface = object;

  switch ((enum IfParameter)parameter)
  {
    case IF_RATE:
    {
      const uint32_t rate = *(const uint32_t *)data;
      uint32_t prescaler = 0;

      if (computePrescaler(rate, &prescaler))
      {
        TPIU->ACPR = ACPR_PRESCALER(prescaler);
        interface->rate = rate;
        return E_OK;
      }
      else
        return E_VALUE;
    }

    default:
      return E_INVALID;
  }
}
/*----------------------------------------------------------------------------*/
static size_t swoWrite(void *, const void *buffer, size_t length)
{
  const uint8_t *data = buffer;
  size_t pending = length;

  while (pending >= 4)
  {
    uint32_t word;
    memcpy(&word, data, sizeof(word));

    while (ITM->TCR & TCR_BUSY);
    ITM->STIM[0] = toLittleEndian32(word);

    data += 4;
    pending -= 4;
  }

  if (pending >= 2)
  {
    uint16_t word;
    memcpy(&word, data, sizeof(word));

    while (ITM->TCR & TCR_BUSY);
    *(volatile uint16_t *)&ITM->STIM[0] = toLittleEndian16(word);

    data += 2;
    pending -= 2;
  }

  if (pending > 0)
  {
    while (ITM->TCR & TCR_BUSY);
    *(volatile uint8_t *)&ITM->STIM[0] = *data;
  }

  return length;
}
