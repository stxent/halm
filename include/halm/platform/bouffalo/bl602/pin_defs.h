/*
 * halm/platform/bouffalo/bl602/pin_defs.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_BOUFFALO_BL602_PIN_DEFS_H_
#define HALM_PLATFORM_BOUFFALO_BL602_PIN_DEFS_H_
/*----------------------------------------------------------------------------*/
#include <xcore/bits.h>
/*----------------------------------------------------------------------------*/
#define INTERRUPT_CLEAR_TIMEOUT         32
/*------------------GPIO Configuration Control registers----------------------*/
enum
{
  DRV_LEVEL_0,
  DRV_LEVEL_1,
  DRV_LEVEL_2,
  DRV_LEVEL_3
};

/* Input Enable */
#define GPIO_CFGCTL_IE                  BIT(0)
/* Schmitt Trigger Control */
#define GPIO_CFGCTL_SMT                 BIT(1)

/* Driving Control */
#define GPIO_CFGCTL_DRV_MASK            BIT_FIELD(MASK(2), 2)
#define GPIO_CFGCTL_DRV(value)          BIT_FIELD((value), 2)
#define GPIO_CFGCTL_DRV_VALUE(reg) \
    FIELD_VALUE((reg), GPIO_CFGCTL_DRV_MASK, 2)

/* Pull Up and Pull Down Control */
#define GPIO_CFGCTL_PU                  BIT(4)
#define GPIO_CFGCTL_PD                  BIT(5)

/* Function Select */
#define GPIO_CFGCTL_FUNC_MASK           BIT_FIELD(MASK(4), 8)
#define GPIO_CFGCTL_FUNC(value)         BIT_FIELD((value), 8)
#define GPIO_CFGCTL_FUNC_VALUE(reg) \
    FIELD_VALUE((reg), GPIO_CFGCTL_FUNC_MASK, 8)

/* Full 16-bit pin field mask */
#define GPIO_CFGCTL_MASK                MASK(16)
/*------------------GPIO Interrupt Mode Set Register--------------------------*/
/* Interrupt trigger mode values */
enum
{
  GPIO_INT_MODE_NEG_PULSE, /* Falling edge trigger */
  GPIO_INT_MODE_POS_PULSE, /* Rising edge trigger */
  GPIO_INT_MODE_NEG_LEVEL, /* Low level trigger */
  GPIO_INT_MODE_POS_LEVEL  /* High level trigger */
};

/* Interrupt mode (one 3-bit field per pin) */
#define GPIO_INT_MODE_MASK              BIT_FIELD(MASK(3), 0)
#define GPIO_INT_MODE(value)            BIT_FIELD(value, 0)
#define GPIO_INT_MODE_VALUE(reg) \
    FIELD_VALUE(reg, GPIO_INT_MODE_MASK, 0)

/* Interrupt trigger mode (lower 2 bits of the field) */
#define GPIO_INT_MODE_TRIGGER_MASK      BIT_FIELD(MASK(2), 0)
#define GPIO_INT_MODE_TRIGGER(value)    BIT_FIELD(value, 0)
#define GPIO_INT_MODE_TRIGGER_VALUE(reg) \
    FIELD_VALUE(reg, GPIO_INT_MODE_TRIGGER_MASK, 0)

/* Interrupt control mode (1 - async, 0 - sync) */
#define GPIO_INT_MODE_CTRL              BIT(2)
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_BOUFFALO_BL602_PIN_DEFS_H_ */
