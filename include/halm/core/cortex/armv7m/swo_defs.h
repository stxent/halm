/*
 * halm/core/cortex/armv7m/swo_defs.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_CORE_CORTEX_ARMV7M_SWO_DEFS_H_
#define HALM_CORE_CORTEX_ARMV7M_SWO_DEFS_H_
/*----------------------------------------------------------------------------*/
#include <xcore/bits.h>
/*------------------Debug Exception and Monitor Control Register--------------*/
/* Trace Enable */
#define DEMCR_TRCENA                    BIT(24)
/*------------------Trace Enable Register-------------------------------------*/
/* Stimulus Port 0 Enable */
#define TER_PORT                        BIT(0)
/*------------------Trace Privilege Register----------------------------------*/
/* Privilege Mask */
#define TPR_PRIVMASK_MASK               BIT_FIELD(MASK(8), 0)
#define TPR_PRIVMASK(value)             BIT_FIELD((value), 0)
#define TPR_PRIVMASK_VALUE(reg)         FIELD_VALUE(reg, TPR_PRIVMASK_MASK, 0)
/*------------------Trace Control Register------------------------------------*/
/* SWO Trace Port Enable */
#define TCR_ITMENA                      BIT(0)
/* Trace Busy */
#define TCR_BUSY                        BIT(23)

/* Trace Bus Identifier */
#define TCR_TRACEBUSID_MASK             BIT_FIELD(MASK(7), 16)
#define TCR_TRACEBUSID(value)           BIT_FIELD((value), 16)
#define TCR_TRACEBUSID_VALUE(reg)       FIELD_VALUE(reg, TCR_TRACEBUSID_MASK, 16)

/* Trace Enable Register Preset */
#define TCR_TERPRST                     BIT(30)
/*------------------Lock Access Register--------------------------------------*/
/* Unlock Key */
#define LAR_UNLOCK                      0xC5ACCE55U
/*------------------Asynchronous Clock Prescaler Register---------------------*/
/* Prescaler */
#define ACPR_PRESCALER_MASK             BIT_FIELD(MASK(16), 0)
#define ACPR_PRESCALER(value)           BIT_FIELD((value), 0)
#define ACPR_PRESCALER_VALUE(reg)       FIELD_VALUE(reg, ACPR_PRESCALER_MASK, 0)
/*------------------Selected Pin Protocol Register----------------------------*/
enum
{
  PROTOCOL_MANCHESTER = 0x01,
  PROTOCOL_NRZ        = 0x02
};

/* Pin Protocol */
#define SPPR_PROTOCOL_MASK              BIT_FIELD(MASK(2), 0)
#define SPPR_PROTOCOL(value)            BIT_FIELD((value), 0)
#define SPPR_PROTOCOL_VALUE(reg)        FIELD_VALUE(reg, SPPR_PROTOCOL_MASK, 0)
/*------------------Formatter and Flush Control Register----------------------*/
/* Enable Flush */
#define FFCR_ENFLT                      BIT(0)

/* Formatter Tracing Zero */
#define FFCR_ENFTZ                      BIT(8)
/*----------------------------------------------------------------------------*/
#endif /* HALM_CORE_CORTEX_ARMV7M_SWO_DEFS_H_ */
