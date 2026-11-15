/*
 * halm/platform/bouffalo/pin_int.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_BOUFFALO_PIN_INT_H_
#define HALM_PLATFORM_BOUFFALO_PIN_INT_H_
/*----------------------------------------------------------------------------*/
#include <halm/interrupt.h>
#include <halm/irq.h>
#include <halm/pin.h>
/*----------------------------------------------------------------------------*/
extern const struct InterruptClass * const PinInt;

struct PinIntConfig
{
  /** Mandatory: pin used as interrupt source. */
  PinNumber pin;
  /** Optional: interrupt priority. */
  IrqPriority priority;
  /** Mandatory: external interrupt trigger. */
  enum InputEvent event;
  /** Optional: enables pull-up or pull-down resistors for input pin. */
  enum PinPull pull;
};

struct PinInt
{
  struct Interrupt base;

  void (*callback)(void *);
  void *callbackArgument;

  /* Pin mask of the input pin */
  uint32_t mask;
  /* Number of the input pin */
  uint8_t pin;
  /* Interrupt enabled flag */
  bool enabled;
};
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_BOUFFALO_PIN_INT_H_ */
