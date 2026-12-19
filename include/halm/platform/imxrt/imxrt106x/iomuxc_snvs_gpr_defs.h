/*
 * halm/platform/imxrt/imxrt106x/iomuxc_snvs_gpr_defs.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_IMXRT_IMXRT106X_IOMUXC_SNVS_GPR_DEFS_H_
#define HALM_PLATFORM_IMXRT_IMXRT106X_IOMUXC_SNVS_GPR_DEFS_H_
/*----------------------------------------------------------------------------*/
#include <xcore/bits.h>
/*------------------GPR3 General Purpose Register-----------------------------*/
/* Set to enable LPSR mode, SNVS domain resets only on SNVS POR */
#define GPR3_LPSR_MODE_ENABLE           BIT(0)
/* Write 1 to clear captured DCDC status (OVER_VOL, OVER_CUR, IN_LOW_VOL) */
#define GPR3_DCDC_STATUS_CAPT_CLR       BIT(1)

/* POR_B pad pull control at power-on reset */
#define GPR3_POR_PULL_TYPE_MASK         BIT_FIELD(MASK(2), 2)
#define GPR3_POR_PULL_TYPE(value)       BIT_FIELD((value), 2)
#define GPR3_POR_PULL_TYPE_VALUE(reg) \
    FIELD_VALUE((reg), GPR3_POR_PULL_TYPE_MASK, 2)

/* DCDC_IN low voltage detect, captured status */
#define GPR3_DCDC_IN_LOW_VOL            BIT(16)
/* DCDC output over current alert, captured status */
#define GPR3_DCDC_OVER_CUR              BIT(17)
/* DCDC output over voltage alert, captured status */
#define GPR3_DCDC_OVER_VOL              BIT(18)
/* DCDC status OK, set when DCDC output is ready */
#define GPR3_DCDC_STS_DC_OK             BIT(19)
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_IMXRT_IMXRT106X_IOMUXC_SNVS_GPR_DEFS_H_ */
