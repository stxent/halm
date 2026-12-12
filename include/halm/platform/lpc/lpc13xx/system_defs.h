/*
 * halm/platform/lpc/lpc13xx/system_defs.h
 * Copyright (C) 2013 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_LPC_SYSTEM_DEFS_H_
#error This header should not be included directly
#endif

#ifndef HALM_PLATFORM_LPC_LPC13XX_SYSTEM_DEFS_H_
#define HALM_PLATFORM_LPC_LPC13XX_SYSTEM_DEFS_H_
/*----------------------------------------------------------------------------*/
#include <xcore/bits.h>
/*------------------Flash Configuration register------------------------------*/
#define FLASHCFG_FLASHTIM_MASK          BIT_FIELD(MASK(2), 0)
#define FLASHCFG_FLASHTIM(value)        BIT_FIELD((value), 0)
#define FLASHCFG_FLASHTIM_VALUE(reg) \
    FIELD_VALUE((reg), FLASHCFG_FLASHTIM_MASK, 0)
/*------------------Peripheral Reset Control register-------------------------*/
#define PRESETCTRL_SSP0                 BIT(0)
#define PRESETCTRL_I2C                  BIT(1)
#define PRESETCTRL_SSP1                 BIT(2)
/*------------------Power Control register------------------------------------*/
#define PCON_DPDEN                      BIT(1)
#define PCON_SLEEPFLAG                  BIT(8)
#define PCON_DPDFLAG                    BIT(11)
/*------------------System Reset Status register------------------------------*/
#define SYSRESSTAT_POR                  BIT(0)
#define SYSRESSTAT_EXTRST               BIT(1)
#define SYSRESSTAT_WDT                  BIT(2)
#define SYSRESSTAT_BOD                  BIT(3)
#define SYSRESSTAT_SYSRST               BIT(4)
/*------------------Trace Clock Divider register------------------------------*/
#define TRACECLKDIV_DIV_MASK            BIT_FIELD(MASK(8), 0)
#define TRACECLKDIV_DIV(value)          BIT_FIELD((value), 0)
#define TRACECLKDIV_DIV_VALUE(reg) \
    FIELD_VALUE((reg), TRACECLKDIV_DIV_MASK, 0)
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_LPC_LPC13XX_SYSTEM_DEFS_H_ */
