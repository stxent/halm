/*
 * halm/platform/bouffalo/adc_defs.h
 * Copyright (C) 2026 Author
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_BOUFFALO_ADC_DEFS_H_
#define HALM_PLATFORM_BOUFFALO_ADC_DEFS_H_
/*----------------------------------------------------------------------------*/
#include <xcore/bits.h>
/*------------------Interface Configuration Register--------------------------*/
enum
{
  FIFOTHL_1_DATA  = 0,
  FIFOTHL_4_DATA  = 1,
  FIFOTHL_8_DATA  = 2,
  FIFOTHL_16_DATA = 3
};

/* GPADC DMA enable */
#define GPIP_CONFIG_DMAEN               BIT(0)
/* FIFO clear, write 1 to clear */
#define GPIP_CONFIG_FIFOCLR             BIT(1)
/* FIFO not empty flag */
#define GPIP_CONFIG_FIFONE              BIT(2)
/* FIFO full flag */
#define GPIP_CONFIG_FIFOFULL            BIT(3)
/* Conversion data ready interrupt flag */
#define GPIP_CONFIG_RDY                 BIT(4)
/* FIFO overrun interrupt flag */
#define GPIP_CONFIG_FIFOOR              BIT(5)
/* FIFO underrun interrupt flag */
#define GPIP_CONFIG_FIFOUR              BIT(6)
/* Write 1 to clear the ready flag */
#define GPIP_CONFIG_RDYCLR              BIT(8)
/* Write 1 to clear the overrun flag */
#define GPIP_CONFIG_ORCL                BIT(9)
/* Write 1 to clear the underrun flag */
#define GPIP_CONFIG_URCL                BIT(10)
/* Write 1 to mask the ready interrupt */
#define GPIP_CONFIG_RDYM                BIT(12)
/* Write 1 to mask the overrun interrupt */
#define GPIP_CONFIG_FORM                BIT(13)
/* Write 1 to mask the underrun interrupt */
#define GPIP_CONFIG_FURM                BIT(14)

/* FIFO data count */
#define GPIP_CONFIG_FIFODACN_MASK       BIT_FIELD(MASK(6), 16)
#define GPIP_CONFIG_FIFODACN(value)     BIT_FIELD(value, 16)
#define GPIP_CONFIG_FIFODACN_VALUE(reg) \
    FIELD_VALUE(reg, GPIP_CONFIG_FIFODACN_MASK, 16)

/* FIFO threshold: 1, 4, 8 or 16 data */
#define GPIP_CONFIG_FIFOTHL_MASK        BIT_FIELD(MASK(2), 22)
#define GPIP_CONFIG_FIFOTHL(value)      BIT_FIELD(value, 22)
#define GPIP_CONFIG_FIFOTHL_VALUE(reg) \
    FIELD_VALUE(reg, GPIP_CONFIG_FIFOTHL_MASK, 22)
/*------------------Command Register------------------------------------------*/
enum
{
  MPG_0DB   = 0,
  MPG_6DB   = 1,
  MPG_M6DB  = 2,
  MPG_12DB  = 3
};

/* Global ADC enable */
#define AON_CMD_GEN                     BIT(0)
/* Start conversion */
#define AON_CMD_CSTA                    BIT(1)
/* Software reset of the whole block */
#define AON_CMD_SRST                    BIT(2)

/* Negative input select in non-scan mode */
#define AON_CMD_NEGSEL_MASK             BIT_FIELD(MASK(5), 3)
#define AON_CMD_NEGSEL(value)           BIT_FIELD(value, 3)
#define AON_CMD_NEGSEL_VALUE(reg)       FIELD_VALUE(reg, AON_CMD_NEGSEL_MASK, 3)

/* Positive input select in non-scan mode */
#define AON_CMD_POSSEL_MASK             BIT_FIELD(MASK(5), 8)
#define AON_CMD_POSSEL(value)           BIT_FIELD(value, 8)
#define AON_CMD_POSSEL_VALUE(reg)       FIELD_VALUE(reg, AON_CMD_POSSEL_MASK, 8)

/* Connect negative input to ground */
#define AON_CMD_NG                      BIT(13)
/* Micbias power on */
#define AON_CMD_MBIEN                   BIT(14)
/* Mic programmable gain amplifier enable */
#define AON_CMD_MPEN                    BIT(15)
/* Bypass micboost amplifier */
#define AON_CMD_BMB                     BIT(16)
/* Dynamic weight averaging enable */
#define AON_CMD_DWEN                    BIT(18)
/* MIC2 differential input enable */
#define AON_CMD_M2D                     BIT(19)
/* MIC1 differential input enable */
#define AON_CMD_M1D                     BIT(20)

/* Mic PGA2 gain: 0dB, 6dB, -6dB or 12dB */
#define AON_CMD_MPG_MASK                BIT_FIELD(MASK(2), 21)
#define AON_CMD_MPG(value)              BIT_FIELD(value, 21)
#define AON_CMD_MPG_VALUE(reg)          FIELD_VALUE(reg, AON_CMD_MPG_MASK, 21)

/* Micboost 32dB enable, 0: 16dB */
#define AON_CMD_MBEN                    BIT(23)
/* Chip sensor test enable */
#define AON_CMD_CSPU                    BIT(27)

/* Sensor output current channel select */
#define AON_CMD_SENSEL_MASK             BIT_FIELD(MASK(2), 28)
#define AON_CMD_SENSEL(value)           BIT_FIELD(value, 28)
#define AON_CMD_SENSEL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CMD_SENSEL_MASK, 28)

/* Sensor DC test mux enable */
#define AON_CMD_STEN                    BIT(30)
/*------------------Configuration 1 Register----------------------------------*/
enum
{
  V11SEL_1P0V   = 0,
  V11SEL_1P1V   = 1,
  V11SEL_1P18V  = 2,
  V11SEL_1P26V  = 3
};

enum
{
  V18SEL_1P62V  = 0,
  V18SEL_1P72V  = 1,
  V18SEL_1P82V  = 2,
  V18SEL_1P92V  = 3
};

/* Offset calibration enable */
#define AON_CONFIG1_OCEN                BIT(0)
/* Continuous conversion enable */
#define AON_CONFIG1_CTCV                BIT(1)

/* Resolution and over-sampling rate select */
#define AON_CONFIG1_RSSEL_MASK          BIT_FIELD(MASK(3), 2)
#define AON_CONFIG1_RSSEL(value)        BIT_FIELD(value, 2)
#define AON_CONFIG1_RSSEL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG1_RSSEL_MASK, 2)

/* Analog 2MHz clock inversion */
#define AON_CONFIG1_CAIV                BIT(17)

/* Analog 32MHz clock division ratio */
#define AON_CONFIG1_CDRD_MASK           BIT_FIELD(MASK(3), 18)
#define AON_CONFIG1_CDRD(value)         BIT_FIELD(value, 18)
#define AON_CONFIG1_CDRD_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG1_CDRD_MASK, 18)

/* Scan mode sequence length */
#define AON_CONFIG1_SCLEN_MASK          BIT_FIELD(MASK(4), 21)
#define AON_CONFIG1_SCLEN(value)        BIT_FIELD(value, 21)
#define AON_CONFIG1_SCLEN_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG1_SCLEN_MASK, 21)

/* Scan mode channel select enable */
#define AON_CONFIG1_SCEN                BIT(25)
/* Dither compensation enable */
#define AON_CONFIG1_DTEN                BIT(26)

/* Internal VDD11 select */
#define AON_CONFIG1_V11SEL_MASK         BIT_FIELD(MASK(2), 27)
#define AON_CONFIG1_V11SEL(value)       BIT_FIELD(value, 27)
#define AON_CONFIG1_V11SEL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG1_V11SEL_MASK, 27)

/* Internal VDD18 select */
#define AON_CONFIG1_V18SEL_MASK         BIT_FIELD(MASK(2), 29)
#define AON_CONFIG1_V18SEL(value)       BIT_FIELD(value, 29)
#define AON_CONFIG1_V18SEL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG1_V18SEL_MASK, 29)
/*------------------Configuration 2 Register----------------------------------*/
enum
{
  CM_ALL_OFF            = 0,
  CM_VREF_AZ_ON         = 1,
  CM_VREF_AZ_PGA_ON     = 2,
  CM_VREF_AZ_PGA_RPC_ON = 3
};

enum
{
  PVCM_1P0V = 0,
  PVCM_1P2V = 1,
  PVCM_1P4V = 2,
  PVCM_1P6V = 3
};

/* Gain codes for PGA1GAIN and PGA2GAIN, code 7 is also gain 32 */
enum
{
  PGAGAIN_DISABLE = 0,
  PGAGAIN_1       = 1,
  PGAGAIN_2       = 2,
  PGAGAIN_4       = 3,
  PGAGAIN_8       = 4,
  PGAGAIN_16      = 5,
  PGAGAIN_32      = 6
};

/* Differential input mode enable */
#define AON_CONFIG2_DIFM                BIT(2)
/* Reference select: 3.3V or 1.8V */
#define AON_CONFIG2_VRFS                BIT(3)
/* VBAT sensor enable */
#define AON_CONFIG2_VBEN                BIT(4)
/* Temperature diode, 0: internal, 1: external */
#define AON_CONFIG2_DDM                 BIT(5)
/* Temperature sensor enable */
#define AON_CONFIG2_TSEN                BIT(6)

/* Audio PGA output common mode control */
#define AON_CONFIG2_PVCM_MASK           BIT_FIELD(MASK(2), 7)
#define AON_CONFIG2_PVCM(value)         BIT_FIELD(value, 7)
#define AON_CONFIG2_PVCM_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_PVCM_MASK, 7)

/* PGA offset calibration */
#define AON_CONFIG2_POCAL_MASK          BIT_FIELD(MASK(4), 9)
#define AON_CONFIG2_POCAL(value)        BIT_FIELD(value, 9)
#define AON_CONFIG2_POCAL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_POCAL_MASK, 9)

/* PGA enable */
#define AON_CONFIG2_PEN                 BIT(13)
/* PGA input VCM bias enable */
#define AON_CONFIG2_PCEN                BIT(14)

/* Vref AZ and PGA chop mode control */
#define AON_CONFIG2_CM_MASK             BIT_FIELD(MASK(2), 15)
#define AON_CONFIG2_CM(value)           BIT_FIELD(value, 15)
#define AON_CONFIG2_CM_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_CM_MASK, 15)

/* Bias current select, 0: full, 1: half */
#define AON_CONFIG2_BSEL                BIT(17)
/* Analog test enable */
#define AON_CONFIG2_ATEN                BIT(18)

/* Test point select */
#define AON_CONFIG2_TESTSEL_MASK        BIT_FIELD(MASK(3), 19)
#define AON_CONFIG2_TESTSEL(value)      BIT_FIELD(value, 19)
#define AON_CONFIG2_TESTSEL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_TESTSEL_MASK, 19)

/* PGA2 gain */
#define AON_CONFIG2_PGA2GAIN_MASK       BIT_FIELD(MASK(3), 22)
#define AON_CONFIG2_PGA2GAIN(value)     BIT_FIELD(value, 22)
#define AON_CONFIG2_PGA2GAIN_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_PGA2GAIN_MASK, 22)

/* PGA1 gain */
#define AON_CONFIG2_PGA1GAIN_MASK       BIT_FIELD(MASK(3), 25)
#define AON_CONFIG2_PGA1GAIN(value)     BIT_FIELD(value, 25)
#define AON_CONFIG2_PGA1GAIN_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_PGA1GAIN_MASK, 25)

/* ADC conversion speed select */
#define AON_CONFIG2_DLYSEL_MASK         BIT_FIELD(MASK(3), 28)
#define AON_CONFIG2_DLYSEL(value)       BIT_FIELD(value, 28)
#define AON_CONFIG2_DLYSEL_VALUE(reg) \
    FIELD_VALUE(reg, AON_CONFIG2_DLYSEL_MASK, 28)

/* TSEN diode current select */
#define AON_CONFIG2_TDCR                BIT(31)
/*------------------Scan Positive/Negative Sequence registers-----------------*/
/* Positive or negative channel of scan slot N (six slots per register) */
#define AON_SCAN_MASK(channel)          BIT_FIELD(MASK(5), (channel) * 5)
#define AON_SCAN(channel, value)        BIT_FIELD(value, (channel) * 5)
#define AON_SCAN_VALUE(channel, reg) \
    FIELD_VALUE(reg, AON_SCAN_MASK(channel), (channel) * 5)
/*------------------Status Register-------------------------------------------*/
/* Conversion data ready flag */
#define AON_STATUS_DRDY                 BIT(0)
/*------------------Interrupt Status Register---------------------------------*/
/* Negative side saturation interrupt flag */
#define AON_ISR_NS                      BIT(0)
/* Positive side saturation interrupt flag */
#define AON_ISR_PS                      BIT(1)
/* Write 1 to clear the negative saturation flag */
#define AON_ISR_NSC                     BIT(4)
/* Write 1 to clear the positive saturation flag */
#define AON_ISR_PSC                     BIT(5)
/* Write 1 to mask the negative saturation interrupt */
#define AON_ISR_NSM                     BIT(8)
/* Write 1 to mask the positive saturation interrupt */
#define AON_ISR_PSM                     BIT(9)
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_BOUFFALO_ADC_DEFS_H_ */
