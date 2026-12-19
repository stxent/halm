/*
 * halm/platform/imxrt/imxrt106x/iomuxc_gpr_defs.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_IMXRT_IMXRT106X_IOMUXC_GPR_DEFS_H_
#define HALM_PLATFORM_IMXRT_IMXRT106X_IOMUXC_GPR_DEFS_H_
/*----------------------------------------------------------------------------*/
#include <xcore/bits.h>
/*------------------General Purpose Register 1--------------------------------*/
/* SAI1 MCLK1 source select */
#define GPR1_SAI1_MCLK1_SEL_MASK        BIT_FIELD(MASK(3), 0)
#define GPR1_SAI1_MCLK1_SEL(value)      BIT_FIELD((value), 0)
#define GPR1_SAI1_MCLK1_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR1_SAI1_MCLK1_SEL_MASK, 0)

/* SAI1 MCLK2 source select */
#define GPR1_SAI1_MCLK2_SEL_MASK        BIT_FIELD(MASK(3), 3)
#define GPR1_SAI1_MCLK2_SEL(value)      BIT_FIELD((value), 3)
#define GPR1_SAI1_MCLK2_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR1_SAI1_MCLK2_SEL_MASK, 3)

/* SAI1 MCLK3 source select */
#define GPR1_SAI1_MCLK3_SEL_MASK        BIT_FIELD(MASK(2), 6)
#define GPR1_SAI1_MCLK3_SEL(value)      BIT_FIELD((value), 6)
#define GPR1_SAI1_MCLK3_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR1_SAI1_MCLK3_SEL_MASK, 6)

/* SAI2 MCLK3 source select */
#define GPR1_SAI2_MCLK3_SEL_MASK        BIT_FIELD(MASK(2), 8)
#define GPR1_SAI2_MCLK3_SEL(value)      BIT_FIELD((value), 8)
#define GPR1_SAI2_MCLK3_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR1_SAI2_MCLK3_SEL_MASK, 8)

/* SAI3 MCLK3 source select */
#define GPR1_SAI3_MCLK3_SEL_MASK        BIT_FIELD(MASK(2), 10)
#define GPR1_SAI3_MCLK3_SEL(value)      BIT_FIELD((value), 10)
#define GPR1_SAI3_MCLK3_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR1_SAI3_MCLK3_SEL_MASK, 10)

/* Global interrupt "0" bit (connected to ARM M7 IRQ#0 and GPC) */
#define GPR1_GINT                       BIT(12)
/* ENET1 reference clock mode select */
#define GPR1_ENET1_CLK_SEL              BIT(13)
/* ENET2 reference clock mode select */
#define GPR1_ENET2_CLK_SEL              BIT(14)
/* ENET1_TX_CLK data direction control */
#define GPR1_ENET1_TX_CLK_DIR           BIT(17)
/* ENET2_TX_CLK data direction control */
#define GPR1_ENET2_TX_CLK_DIR           BIT(18)
/* SAI1.MCLK signal direction control */
#define GPR1_SAI1_MCLK_DIR              BIT(19)
/* SAI2.MCLK signal direction control */
#define GPR1_SAI2_MCLK_DIR              BIT(20)
/* SAI3.MCLK signal direction control */
#define GPR1_SAI3_MCLK_DIR              BIT(21)
/* Exclusive monitor response select of illegal command */
#define GPR1_EXC_MON                    BIT(22)
/* ENET and ENET2 ipg_clk_s clock gating enable */
#define GPR1_ENET_IPG_CLK_S_EN          BIT(23)
/* ARM CM7 platform AHB clock enable */
#define GPR1_CM7_FORCE_HCLK_EN          BIT(31)
/*------------------General Purpose Register 2--------------------------------*/
/* AXBS_L AHBXL master has higher priority */
#define GPR2_AXBS_L_AHBXL_HIGH_PRIORITY BIT(0)
/* AXBS_L DMA master has higher priority */
#define GPR2_AXBS_L_DMA_HIGH_PRIORITY   BIT(1)
/* Force Round Robin in AXBS_L */
#define GPR2_AXBS_L_FORCE_ROUND_ROBIN   BIT(2)
/* AXBS_P M0 master has higher priority */
#define GPR2_AXBS_P_M0_HIGH_PRIORITY    BIT(3)
/* AXBS_P M1 master has higher priority */
#define GPR2_AXBS_P_M1_HIGH_PRIORITY    BIT(4)
/* Force Round Robin in AXBS_P */
#define GPR2_AXBS_P_FORCE_ROUND_ROBIN   BIT(5)
/* Disable CANFD filter */
#define GPR2_CANFD_FILTER_BYPASS        BIT(6)
/* Enable power saving features on L2 memory */
#define GPR2_L2_MEM_EN_POWERSAVING      BIT(12)
/* Automatically gate off RAM clock when RAM is not accessed */
#define GPR2_RAM_AUTO_CLK_GATING_EN     BIT(13)
/* L2 memory deep-sleep mode control */
#define GPR2_L2_MEM_DEEPSLEEP           BIT(14)

/* Divider ratio for mclk from hmclk: f_mclk = f_hmclk/(n+1) */
#define GPR2_MQS_CLK_DIV_MASK           BIT_FIELD(MASK(8), 16)
#define GPR2_MQS_CLK_DIV(value)         BIT_FIELD((value), 16)
#define GPR2_MQS_CLK_DIV_VALUE(reg) \
    FIELD_VALUE((reg), GPR2_MQS_CLK_DIV_MASK, 16)

/* MQS software reset */
#define GPR2_MQS_SW_RST                 BIT(24)
/* MQS enable */
#define GPR2_MQS_EN                     BIT(25)
/* Used to control the PWM oversampling rate compared with mclk */
#define GPR2_MQS_OVERSAMPLE             BIT(26)
/* QTIMER1 timer counter freeze */
#define GPR2_QTIMER1_TMR_CNTS_FREEZE    BIT(28)
/* QTIMER2 timer counter freeze */
#define GPR2_QTIMER2_TMR_CNTS_FREEZE    BIT(29)
/* QTIMER3 timer counter freeze */
#define GPR2_QTIMER3_TMR_CNTS_FREEZE    BIT(30)
/* QTIMER4 timer counter freeze */
#define GPR2_QTIMER4_TMR_CNTS_FREEZE    BIT(31)
/*------------------General Purpose Register 3--------------------------------*/
/* OCRAM pipeline control: write addr, write data, read addr, wait state */
#define GPR3_OCRAM_CTL_MASK             BIT_FIELD(MASK(4), 0)
#define GPR3_OCRAM_CTL(value)           BIT_FIELD((value), 0)
#define GPR3_OCRAM_CTL_VALUE(reg) \
    FIELD_VALUE((reg), GPR3_OCRAM_CTL_MASK, 0)

/* Select 128-bit dcp key from 256-bit key from snvs/ocotp */
#define GPR3_DCP_KEY_SEL                BIT(4)

/* OCRAM2 pipeline control: write addr, write data, read addr, wait state */
#define GPR3_OCRAM2_CTL_MASK            BIT_FIELD(MASK(4), 8)
#define GPR3_OCRAM2_CTL(value)          BIT_FIELD((value), 8)
#define GPR3_OCRAM2_CTL_VALUE(reg) \
    FIELD_VALUE((reg), GPR3_OCRAM2_CTL_MASK, 8)

/* Request to halt axbs_l */
#define GPR3_AXBS_L_HALT_REQ            BIT(15)

/* Status of OCRAM pipeline settings controlled by OCRAM_CTL */
#define GPR3_OCRAM_STATUS_MASK          BIT_FIELD(MASK(4), 16)
#define GPR3_OCRAM_STATUS(value)        BIT_FIELD((value), 16)
#define GPR3_OCRAM_STATUS_VALUE(reg) \
    FIELD_VALUE((reg), GPR3_OCRAM_STATUS_MASK, 16)

/* Status of OCRAM2 pipeline settings controlled by OCRAM2_CTL */
#define GPR3_OCRAM2_STATUS_MASK         BIT_FIELD(MASK(4), 24)
#define GPR3_OCRAM2_STATUS(value)       BIT_FIELD((value), 24)
#define GPR3_OCRAM2_STATUS_VALUE(reg) \
    FIELD_VALUE((reg), GPR3_OCRAM2_STATUS_MASK, 24)

/* This bit shows the status of axbs_l */
#define GPR3_AXBS_L_HALTED              BIT(31)
/*------------------General Purpose Register 4--------------------------------*/
/* EDMA stop request */
#define GPR4_EDMA_STOP_REQ              BIT(0)
/* CAN1 stop request */
#define GPR4_CAN1_STOP_REQ              BIT(1)
/* CAN2 stop request */
#define GPR4_CAN2_STOP_REQ              BIT(2)
/* TRNG stop request */
#define GPR4_TRNG_STOP_REQ              BIT(3)
/* ENET stop request */
#define GPR4_ENET_STOP_REQ              BIT(4)
/* SAI1 stop request */
#define GPR4_SAI1_STOP_REQ              BIT(5)
/* SAI2 stop request */
#define GPR4_SAI2_STOP_REQ              BIT(6)
/* SAI3 stop request */
#define GPR4_SAI3_STOP_REQ              BIT(7)
/* ENET2 stop request */
#define GPR4_ENET2_STOP_REQ             BIT(8)
/* SEMC stop request */
#define GPR4_SEMC_STOP_REQ              BIT(9)
/* PIT stop request */
#define GPR4_PIT_STOP_REQ               BIT(10)
/* FlexSPI stop request */
#define GPR4_FLEXSPI_STOP_REQ           BIT(11)
/* FlexIO1 stop request */
#define GPR4_FLEXIO1_STOP_REQ           BIT(12)
/* FlexIO2 stop request */
#define GPR4_FLEXIO2_STOP_REQ           BIT(13)
/* On-platform flexio3 stop request */
#define GPR4_FLEXIO3_STOP_REQ           BIT(14)
/* FlexSPI2 stop request */
#define GPR4_FLEXSPI2_STOP_REQ          BIT(15)
/* EDMA stop acknowledge */
#define GPR4_EDMA_STOP_ACK              BIT(16)
/* CAN1 stop acknowledge */
#define GPR4_CAN1_STOP_ACK              BIT(17)
/* CAN2 stop acknowledge */
#define GPR4_CAN2_STOP_ACK              BIT(18)
/* TRNG stop acknowledge */
#define GPR4_TRNG_STOP_ACK              BIT(19)
/* ENET stop acknowledge */
#define GPR4_ENET_STOP_ACK              BIT(20)
/* SAI1 stop acknowledge */
#define GPR4_SAI1_STOP_ACK              BIT(21)
/* SAI2 stop acknowledge */
#define GPR4_SAI2_STOP_ACK              BIT(22)
/* SAI3 stop acknowledge */
#define GPR4_SAI3_STOP_ACK              BIT(23)
/* ENET2 stop acknowledge */
#define GPR4_ENET2_STOP_ACK             BIT(24)
/* SEMC stop acknowledge */
#define GPR4_SEMC_STOP_ACK              BIT(25)
/* PIT stop acknowledge */
#define GPR4_PIT_STOP_ACK               BIT(26)
/* FLEXSPI stop acknowledge */
#define GPR4_FLEXSPI_STOP_ACK           BIT(27)
/* FLEXIO1 stop acknowledge */
#define GPR4_FLEXIO1_STOP_ACK           BIT(28)
/* FLEXIO2 stop acknowledge */
#define GPR4_FLEXIO2_STOP_ACK           BIT(29)
/* On-platform FLEXIO3 stop acknowledge */
#define GPR4_FLEXIO3_STOP_ACK           BIT(30)
/* FLEXSPI2 stop acknowledge */
#define GPR4_FLEXSPI2_STOP_ACK          BIT(31)
/*------------------General Purpose Register 5--------------------------------*/
/* WDOG1 Timeout Mask */
#define GPR5_WDOG1_MASK                 BIT(6)
/* WDOG2 Timeout Mask */
#define GPR5_WDOG2_MASK                 BIT(7)
/* GPT2 input capture channel 1 source select */
#define GPR5_GPT2_CAPIN1_SEL            BIT(23)
/* GPT2 input capture channel 2 source select */
#define GPR5_GPT2_CAPIN2_SEL            BIT(24)
/* ENET input timer event3 source select */
#define GPR5_ENET_EVENT3IN_SEL          BIT(25)
/* ENET2 input timer event3 source select */
#define GPR5_ENET2_EVENT3IN_SEL         BIT(26)
/* GPT1 1 MHz clock source select */
#define GPR5_VREF_1M_CLK_GPT1           BIT(28)
/* GPT2 1 MHz clock source select */
#define GPR5_VREF_1M_CLK_GPT2           BIT(29)
/*------------------General Purpose Register 6--------------------------------*/
/* QTIMER1 TMR0 input select */
#define GPR6_QTIMER1_TRM0_INPUT_SEL     BIT(0)
/* QTIMER1 TMR1 input select */
#define GPR6_QTIMER1_TRM1_INPUT_SEL     BIT(1)
/* QTIMER1 TMR2 input select */
#define GPR6_QTIMER1_TRM2_INPUT_SEL     BIT(2)
/* QTIMER1 TMR3 input select */
#define GPR6_QTIMER1_TRM3_INPUT_SEL     BIT(3)
/* QTIMER2 TMR0 input select */
#define GPR6_QTIMER2_TRM0_INPUT_SEL     BIT(4)
/* QTIMER2 TMR1 input select */
#define GPR6_QTIMER2_TRM1_INPUT_SEL     BIT(5)
/* QTIMER2 TMR2 input select */
#define GPR6_QTIMER2_TRM2_INPUT_SEL     BIT(6)
/* QTIMER2 TMR3 input select */
#define GPR6_QTIMER2_TRM3_INPUT_SEL     BIT(7)
/* QTIMER3 TMR0 input select */
#define GPR6_QTIMER3_TRM0_INPUT_SEL     BIT(8)
/* QTIMER3 TMR1 input select */
#define GPR6_QTIMER3_TRM1_INPUT_SEL     BIT(9)
/* QTIMER3 TMR2 input select */
#define GPR6_QTIMER3_TRM2_INPUT_SEL     BIT(10)
/* QTIMER3 TMR3 input select */
#define GPR6_QTIMER3_TRM3_INPUT_SEL     BIT(11)
/* QTIMER4 TMR0 input select */
#define GPR6_QTIMER4_TRM0_INPUT_SEL     BIT(12)
/* QTIMER4 TMR1 input select */
#define GPR6_QTIMER4_TRM1_INPUT_SEL     BIT(13)
/* QTIMER4 TMR2 input select */
#define GPR6_QTIMER4_TRM2_INPUT_SEL     BIT(14)
/* QTIMER4 TMR3 input select */
#define GPR6_QTIMER4_TRM3_INPUT_SEL     BIT(15)
/* IOMUXC XBAR_INOUT4 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_4      BIT(16)
/* IOMUXC XBAR_INOUT5 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_5      BIT(17)
/* IOMUXC XBAR_INOUT6 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_6      BIT(18)
/* IOMUXC XBAR_INOUT7 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_7      BIT(19)
/* IOMUXC XBAR_INOUT8 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_8      BIT(20)
/* IOMUXC XBAR_INOUT9 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_9      BIT(21)
/* IOMUXC XBAR_INOUT10 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_10     BIT(22)
/* IOMUXC XBAR_INOUT11 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_11     BIT(23)
/* IOMUXC XBAR_INOUT12 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_12     BIT(24)
/* IOMUXC XBAR_INOUT13 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_13     BIT(25)
/* IOMUXC XBAR_INOUT14 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_14     BIT(26)
/* IOMUXC XBAR_INOUT15 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_15     BIT(27)
/* IOMUXC XBAR_INOUT16 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_16     BIT(28)
/* IOMUXC XBAR_INOUT17 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_17     BIT(29)
/* IOMUXC XBAR_INOUT18 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_18     BIT(30)
/* IOMUXC XBAR_INOUT19 function direction select */
#define GPR6_IOMUXC_XBAR_DIR_SEL_19     BIT(31)
/*------------------General Purpose Register 7--------------------------------*/
/* LPI2C1 stop request */
#define GPR7_LPI2C1_STOP_REQ            BIT(0)
/* LPI2C2 stop request */
#define GPR7_LPI2C2_STOP_REQ            BIT(1)
/* LPI2C3 stop request */
#define GPR7_LPI2C3_STOP_REQ            BIT(2)
/* LPI2C4 stop request */
#define GPR7_LPI2C4_STOP_REQ            BIT(3)
/* LPSPI1 stop request */
#define GPR7_LPSPI1_STOP_REQ            BIT(4)
/* LPSPI2 stop request */
#define GPR7_LPSPI2_STOP_REQ            BIT(5)
/* LPSPI3 stop request */
#define GPR7_LPSPI3_STOP_REQ            BIT(6)
/* LPSPI4 stop request */
#define GPR7_LPSPI4_STOP_REQ            BIT(7)
/* LPUART1 stop request */
#define GPR7_LPUART1_STOP_REQ           BIT(8)
/* LPUART2 stop request */
#define GPR7_LPUART2_STOP_REQ           BIT(9)
/* LPUART3 stop request */
#define GPR7_LPUART3_STOP_REQ           BIT(10)
/* LPUART4 stop request */
#define GPR7_LPUART4_STOP_REQ           BIT(11)
/* LPUART5 stop request */
#define GPR7_LPUART5_STOP_REQ           BIT(12)
/* LPUART6 stop request */
#define GPR7_LPUART6_STOP_REQ           BIT(13)
/* LPUART7 stop request */
#define GPR7_LPUART7_STOP_REQ           BIT(14)
/* LPUART8 stop request */
#define GPR7_LPUART8_STOP_REQ           BIT(15)
/* LPI2C1 stop acknowledge */
#define GPR7_LPI2C1_STOP_ACK            BIT(16)
/* LPI2C2 stop acknowledge */
#define GPR7_LPI2C2_STOP_ACK            BIT(17)
/* LPI2C3 stop acknowledge */
#define GPR7_LPI2C3_STOP_ACK            BIT(18)
/* LPI2C4 stop acknowledge */
#define GPR7_LPI2C4_STOP_ACK            BIT(19)
/* LPSPI1 stop acknowledge */
#define GPR7_LPSPI1_STOP_ACK            BIT(20)
/* LPSPI2 stop acknowledge */
#define GPR7_LPSPI2_STOP_ACK            BIT(21)
/* LPSPI3 stop acknowledge */
#define GPR7_LPSPI3_STOP_ACK            BIT(22)
/* LPSPI4 stop acknowledge */
#define GPR7_LPSPI4_STOP_ACK            BIT(23)
/* LPUART1 stop acknowledge */
#define GPR7_LPUART1_STOP_ACK           BIT(24)
/* LPUART2 stop acknowledge */
#define GPR7_LPUART2_STOP_ACK           BIT(25)
/* LPUART3 stop acknowledge */
#define GPR7_LPUART3_STOP_ACK           BIT(26)
/* LPUART4 stop acknowledge */
#define GPR7_LPUART4_STOP_ACK           BIT(27)
/* LPUART5 stop acknowledge */
#define GPR7_LPUART5_STOP_ACK           BIT(28)
/* LPUART6 stop acknowledge */
#define GPR7_LPUART6_STOP_ACK           BIT(29)
/* LPUART7 stop acknowledge */
#define GPR7_LPUART7_STOP_ACK           BIT(30)
/* LPUART8 stop acknowledge */
#define GPR7_LPUART8_STOP_ACK           BIT(31)
/*------------------General Purpose Register 8--------------------------------*/
/* LPI2C1 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPI2C1_IPG_STOP_MODE       BIT(0)
/* LPI2C1 ipg_doze mode */
#define GPR8_LPI2C1_IPG_DOZE            BIT(1)
/* LPI2C2 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPI2C2_IPG_STOP_MODE       BIT(2)
/* LPI2C2 ipg_doze mode */
#define GPR8_LPI2C2_IPG_DOZE            BIT(3)
/* LPI2C3 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPI2C3_IPG_STOP_MODE       BIT(4)
/* LPI2C3 ipg_doze mode */
#define GPR8_LPI2C3_IPG_DOZE            BIT(5)
/* LPI2C4 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPI2C4_IPG_STOP_MODE       BIT(6)
/* LPI2C4 ipg_doze mode */
#define GPR8_LPI2C4_IPG_DOZE            BIT(7)
/* LPSPI1 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPSPI1_IPG_STOP_MODE       BIT(8)
/* LPSPI1 ipg_doze mode */
#define GPR8_LPSPI1_IPG_DOZE            BIT(9)
/* LPSPI2 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPSPI2_IPG_STOP_MODE       BIT(10)
/* LPSPI2 ipg_doze mode */
#define GPR8_LPSPI2_IPG_DOZE            BIT(11)
/* LPSPI3 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPSPI3_IPG_STOP_MODE       BIT(12)
/* LPSPI3 ipg_doze mode */
#define GPR8_LPSPI3_IPG_DOZE            BIT(13)
/* LPSPI4 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPSPI4_IPG_STOP_MODE       BIT(14)
/* LPSPI4 ipg_doze mode */
#define GPR8_LPSPI4_IPG_DOZE            BIT(15)
/* LPUART1 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART1_IPG_STOP_MODE      BIT(16)
/* LPUART1 ipg_doze mode */
#define GPR8_LPUART1_IPG_DOZE           BIT(17)
/* LPUART2 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART2_IPG_STOP_MODE      BIT(18)
/* LPUART2 ipg_doze mode */
#define GPR8_LPUART2_IPG_DOZE           BIT(19)
/* LPUART3 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART3_IPG_STOP_MODE      BIT(20)
/* LPUART3 ipg_doze mode */
#define GPR8_LPUART3_IPG_DOZE           BIT(21)
/* LPUART4 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART4_IPG_STOP_MODE      BIT(22)
/* LPUART4 ipg_doze mode */
#define GPR8_LPUART4_IPG_DOZE           BIT(23)
/* LPUART5 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART5_IPG_STOP_MODE      BIT(24)
/* LPUART5 ipg_doze mode */
#define GPR8_LPUART5_IPG_DOZE           BIT(25)
/* LPUART6 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART6_IPG_STOP_MODE      BIT(26)
/* LPUART6 ipg_doze mode */
#define GPR8_LPUART6_IPG_DOZE           BIT(27)
/* LPUART7 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART7_IPG_STOP_MODE      BIT(28)
/* LPUART7 ipg_doze mode */
#define GPR8_LPUART7_IPG_DOZE           BIT(29)
/* LPUART8 stop mode selection, cannot change when ipg_stop is asserted */
#define GPR8_LPUART8_IPG_STOP_MODE      BIT(30)
/* LPUART8 ipg_doze mode */
#define GPR8_LPUART8_IPG_DOZE           BIT(31)
/*------------------General Purpose Register 10-------------------------------*/
/* ARM non-secure (non-invasive) debug enable */
#define GPR10_NIDEN                     BIT(0)
/* ARM invasive debug enable */
#define GPR10_DBG_EN                    BIT(1)
/* Security error response enable for all security gaskets */
#define GPR10_SEC_ERR_RESP              BIT(2)
/* DCP Key selection bit */
#define GPR10_DCPKEY_OCOTP_OR_KEYMUX    BIT(4)
/* OCRAM TrustZone (TZ) enable */
#define GPR10_OCRAM_TZ_EN               BIT(8)

/* OCRAM TrustZone secure-region start address, 4 KB granularity */
#define GPR10_OCRAM_TZ_ADDR_MASK        BIT_FIELD(MASK(7), 9)
#define GPR10_OCRAM_TZ_ADDR(value)      BIT_FIELD((value), 9)
#define GPR10_OCRAM_TZ_ADDR_VALUE(reg) \
    FIELD_VALUE((reg), GPR10_OCRAM_TZ_ADDR_MASK, 9)

/* Lock NIDEN field for changes */
#define GPR10_LOCK_NIDEN                BIT(16)
/* Lock DBG_EN field for changes */
#define GPR10_LOCK_DBG_EN               BIT(17)
/* Lock SEC_ERR_RESP field for changes */
#define GPR10_LOCK_SEC_ERR_RESP         BIT(18)
/* Lock DCP Key OCOTP/Key MUX selection bit */
#define GPR10_LOCK_DCPKEY_OCOTP_KEYMUX  BIT(20)
/* Lock OCRAM_TZ_EN field for changes */
#define GPR10_LOCK_OCRAM_TZ_EN          BIT(24)

/* Lock OCRAM_TZ_ADDR field for changes */
#define GPR10_LOCK_OCRAM_TZ_ADDR_MASK   BIT_FIELD(MASK(7), 25)
#define GPR10_LOCK_OCRAM_TZ_ADDR(value) BIT_FIELD((value), 25)
#define GPR10_LOCK_OCRAM_TZ_ADDR_VALUE(reg) \
    FIELD_VALUE((reg), GPR10_LOCK_OCRAM_TZ_ADDR_MASK, 25)
/*------------------General Purpose Register 11-------------------------------*/
/* Access control of memory region-0 */
#define GPR11_M7_APC_AC_R0_CTRL_MASK    BIT_FIELD(MASK(2), 0)
#define GPR11_M7_APC_AC_R0_CTRL(value)  BIT_FIELD((value), 0)
#define GPR11_M7_APC_AC_R0_CTRL_VALUE(reg) \
    FIELD_VALUE((reg), GPR11_M7_APC_AC_R0_CTRL_MASK, 0)

/* Access control of memory region-1 */
#define GPR11_M7_APC_AC_R1_CTRL_MASK    BIT_FIELD(MASK(2), 2)
#define GPR11_M7_APC_AC_R1_CTRL(value)  BIT_FIELD((value), 2)
#define GPR11_M7_APC_AC_R1_CTRL_VALUE(reg) \
    FIELD_VALUE((reg), GPR11_M7_APC_AC_R1_CTRL_MASK, 2)

/* Access control of memory region-2 */
#define GPR11_M7_APC_AC_R2_CTRL_MASK    BIT_FIELD(MASK(2), 4)
#define GPR11_M7_APC_AC_R2_CTRL(value)  BIT_FIELD((value), 4)
#define GPR11_M7_APC_AC_R2_CTRL_VALUE(reg) \
    FIELD_VALUE((reg), GPR11_M7_APC_AC_R2_CTRL_MASK, 4)

/* Access control of memory region-3 */
#define GPR11_M7_APC_AC_R3_CTRL_MASK    BIT_FIELD(MASK(2), 6)
#define GPR11_M7_APC_AC_R3_CTRL(value)  BIT_FIELD((value), 6)
#define GPR11_M7_APC_AC_R3_CTRL_VALUE(reg) \
    FIELD_VALUE((reg), GPR11_M7_APC_AC_R3_CTRL_MASK, 6)

/* BEE data decryption of memory region-n (n = 3 to 0) */
#define GPR11_BEE_DE_RX_EN_MASK         BIT_FIELD(MASK(4), 8)
#define GPR11_BEE_DE_RX_EN(value)       BIT_FIELD((value), 8)
#define GPR11_BEE_DE_RX_EN_VALUE(reg) \
    FIELD_VALUE((reg), GPR11_BEE_DE_RX_EN_MASK, 8)
/*------------------General Purpose Register 12-------------------------------*/
/* FlexIO1 stop mode selection */
#define GPR12_FLEXIO1_IPG_STOP_MODE     BIT(0)
/* FLEXIO1 ipg_doze mode */
#define GPR12_FLEXIO1_IPG_DOZE          BIT(1)
/* FlexIO2 stop mode selection */
#define GPR12_FLEXIO2_IPG_STOP_MODE     BIT(2)
/* FLEXIO2 ipg_doze mode */
#define GPR12_FLEXIO2_IPG_DOZE          BIT(3)
/* ACMP stop mode selection */
#define GPR12_ACMP_IPG_STOP_MODE        BIT(4)
/* FlexIO3 stop mode selection */
#define GPR12_FLEXIO3_IPG_STOP_MODE     BIT(5)
/* FLEXIO3 ipg_doze mode */
#define GPR12_FLEXIO3_IPG_DOZE          BIT(6)
/*------------------General Purpose Register 13-------------------------------*/
/* USDHC block cacheable attribute value of AXI read transactions */
#define GPR13_ARCACHE_USDHC             BIT(0)
/* USDHC block cacheable attribute value of AXI write transactions */
#define GPR13_AWCACHE_USDHC             BIT(1)
/* CANFD stop request */
#define GPR13_CANFD_STOP_REQ            BIT(4)
/* ENET block cacheable attribute value of AXI transactions */
#define GPR13_CACHE_ENET                BIT(7)
/* USB block cacheable attribute value of AXI transactions */
#define GPR13_CACHE_USB                 BIT(13)
/* CANFD stop acknowledge */
#define GPR13_CANFD_STOP_ACK            BIT(20)
/*------------------General Purpose Register 14-------------------------------*/
enum
{
  TCMSZ_0KB   = 0,
  TCMSZ_4KB   = 3,
  TCMSZ_8KB   = 4,
  TCMSZ_16KB  = 5,
  TCMSZ_32KB  = 6,
  TCMSZ_64KB  = 7,
  TCMSZ_128KB = 8,
  TCMSZ_256KB = 9,
  TCMSZ_512KB = 10
};

/* Reduces ACMP1 internal bias current by 30% */
#define GPR14_ACMP1_CMP_IGEN_TRIM_DN    BIT(0)
/* Reduces ACMP2 internal bias current by 30% */
#define GPR14_ACMP2_CMP_IGEN_TRIM_DN    BIT(1)
/* Reduces ACMP3 internal bias current by 30% */
#define GPR14_ACMP3_CMP_IGEN_TRIM_DN    BIT(2)
/* Reduces ACMP4 internal bias current by 30% */
#define GPR14_ACMP4_CMP_IGEN_TRIM_DN    BIT(3)
/* Increases ACMP1 internal bias current by 30% */
#define GPR14_ACMP1_CMP_IGEN_TRIM_UP    BIT(4)
/* Increases ACMP2 internal bias current by 30% */
#define GPR14_ACMP2_CMP_IGEN_TRIM_UP    BIT(5)
/* Increases ACMP3 internal bias current by 30% */
#define GPR14_ACMP3_CMP_IGEN_TRIM_UP    BIT(6)
/* Increases ACMP4 internal bias current by 30% */
#define GPR14_ACMP4_CMP_IGEN_TRIM_UP    BIT(7)
/* ACMP1 sample_lv source select */
#define GPR14_ACMP1_SAMPLE_SYNC_EN      BIT(8)
/* ACMP2 sample_lv source select */
#define GPR14_ACMP2_SAMPLE_SYNC_EN      BIT(9)
/* ACMP3 sample_lv source select */
#define GPR14_ACMP3_SAMPLE_SYNC_EN      BIT(10)
/* ACMP4 sample_lv source select */
#define GPR14_ACMP4_SAMPLE_SYNC_EN      BIT(11)

/* ITCM total size configuration */
#define GPR14_CM7_CFGITCMSZ_MASK        BIT_FIELD(MASK(4), 16)
#define GPR14_CM7_CFGITCMSZ(value)      BIT_FIELD((value), 16)
#define GPR14_CM7_CFGITCMSZ_VALUE(reg) \
    FIELD_VALUE((reg), GPR14_CM7_CFGITCMSZ_MASK, 16)

/* ITCM total size configuration */
#define GPR14_CM7_CFGDTCMSZ_MASK        BIT_FIELD(MASK(4), 20)
#define GPR14_CM7_CFGDTCMSZ(value)      BIT_FIELD((value), 20)
#define GPR14_CM7_CFGDTCMSZ_VALUE(reg) \
    FIELD_VALUE((reg), GPR14_CM7_CFGDTCMSZ_MASK, 20)
/*------------------General Purpose Register 16-------------------------------*/
/* ITCM enable initialization out of reset */
#define GPR16_INIT_ITCM_EN              BIT(0)
/* DTCM enable initialization out of reset */
#define GPR16_INIT_DTCM_EN              BIT(1)
/* FlexRAM bank config source select */
#define GPR16_FLEXRAM_BANK_CFG_SEL      BIT(2)

/* Cortex-M7 initial vector table offset address */
#define GPR16_CM7_INIT_VTOR_MASK        BIT_FIELD(MASK(25), 7)
#define GPR16_CM7_INIT_VTOR(value)      BIT_FIELD((value), 7)
#define GPR16_CM7_INIT_VTOR_VALUE(reg) \
    FIELD_VALUE((reg), GPR16_CM7_INIT_VTOR_MASK, 7)
/*------------------General Purpose Register 17-------------------------------*/
/* RAM bank ownership values, 2 bits per bank */
enum
{
  BANK_CFG_UNUSED = 0,
  BANK_CFG_OCRAM  = 1,
  BANK_CFG_DTCM   = 2,
  BANK_CFG_ITCM   = 3
};

/* FlexRAM initial bank allocation, 2 bits per bank (n = 0-15) */
#define GPR17_FLEXRAM_BANK_CFG_MASK     BIT_FIELD(MASK(32), 0)
#define GPR17_FLEXRAM_BANK_CFG(value)   BIT_FIELD((value), 0)
#define GPR17_FLEXRAM_BANK_CFG_VALUE(reg) \
    FIELD_VALUE((reg), GPR17_FLEXRAM_BANK_CFG_MASK, 0)
/*------------------General Purpose Register 18-------------------------------*/
/* Lock M7_APC_AC_R0_BOT field for changes */
#define GPR18_LOCK_M7_APC_AC_R0_BOT     BIT(0)

/* APC end address of memory region-0 */
#define GPR18_M7_APC_AC_R0_BOT_MASK     BIT_FIELD(MASK(29), 3)
#define GPR18_M7_APC_AC_R0_BOT(value)   BIT_FIELD((value), 3)
#define GPR18_M7_APC_AC_R0_BOT_VALUE(reg) \
    FIELD_VALUE((reg), GPR18_M7_APC_AC_R0_BOT_MASK, 3)
/*------------------General Purpose Register 19-------------------------------*/
/* Lock M7_APC_AC_R0_TOP field for changes */
#define GPR19_LOCK_M7_APC_AC_R0_TOP     BIT(0)

/* APC start address of memory region-0 */
#define GPR19_M7_APC_AC_R0_TOP_MASK     BIT_FIELD(MASK(29), 3)
#define GPR19_M7_APC_AC_R0_TOP(value)   BIT_FIELD((value), 3)
#define GPR19_M7_APC_AC_R0_TOP_VALUE(reg) \
    FIELD_VALUE((reg), GPR19_M7_APC_AC_R0_TOP_MASK, 3)
/*------------------General Purpose Register 20-------------------------------*/
/* Lock M7_APC_AC_R1_BOT field for changes */
#define GPR20_LOCK_M7_APC_AC_R1_BOT     BIT(0)

/* APC end address of memory region-1 */
#define GPR20_M7_APC_AC_R1_BOT_MASK     BIT_FIELD(MASK(29), 3)
#define GPR20_M7_APC_AC_R1_BOT(value)   BIT_FIELD((value), 3)
#define GPR20_M7_APC_AC_R1_BOT_VALUE(reg) \
    FIELD_VALUE((reg), GPR20_M7_APC_AC_R1_BOT_MASK, 3)
/*------------------General Purpose Register 21-------------------------------*/
/* Lock M7_APC_AC_R1_TOP field for changes */
#define GPR21_LOCK_M7_APC_AC_R1_TOP     BIT(0)

/* APC start address of memory region-1 */
#define GPR21_M7_APC_AC_R1_TOP_MASK     BIT_FIELD(MASK(29), 3)
#define GPR21_M7_APC_AC_R1_TOP(value)   BIT_FIELD((value), 3)
#define GPR21_M7_APC_AC_R1_TOP_VALUE(reg) \
    FIELD_VALUE((reg), GPR21_M7_APC_AC_R1_TOP_MASK, 3)
/*------------------General Purpose Register 22-------------------------------*/
/* Lock M7_APC_AC_R2_BOT field for changes */
#define GPR22_LOCK_M7_APC_AC_R2_BOT     BIT(0)

/* APC end address of memory region-2 */
#define GPR22_M7_APC_AC_R2_BOT_MASK     BIT_FIELD(MASK(29), 3)
#define GPR22_M7_APC_AC_R2_BOT(value)   BIT_FIELD((value), 3)
#define GPR22_M7_APC_AC_R2_BOT_VALUE(reg) \
    FIELD_VALUE((reg), GPR22_M7_APC_AC_R2_BOT_MASK, 3)
/*------------------General Purpose Register 23-------------------------------*/
/* Lock M7_APC_AC_R2_TOP field for changes */
#define GPR23_LOCK_M7_APC_AC_R2_TOP     BIT(0)

/* APC start address of memory region-2 */
#define GPR23_M7_APC_AC_R2_TOP_MASK     BIT_FIELD(MASK(29), 3)
#define GPR23_M7_APC_AC_R2_TOP(value)   BIT_FIELD((value), 3)
#define GPR23_M7_APC_AC_R2_TOP_VALUE(reg) \
    FIELD_VALUE((reg), GPR23_M7_APC_AC_R2_TOP_MASK, 3)
/*------------------General Purpose Register 24-------------------------------*/
/* Lock M7_APC_AC_R3_BOT field for changes */
#define GPR24_LOCK_M7_APC_AC_R3_BOT     BIT(0)

/* APC end address of memory region-3 */
#define GPR24_M7_APC_AC_R3_BOT_MASK     BIT_FIELD(MASK(29), 3)
#define GPR24_M7_APC_AC_R3_BOT(value)   BIT_FIELD((value), 3)
#define GPR24_M7_APC_AC_R3_BOT_VALUE(reg) \
    FIELD_VALUE((reg), GPR24_M7_APC_AC_R3_BOT_MASK, 3)
/*------------------General Purpose Register 25-------------------------------*/
/* Lock M7_APC_AC_R3_TOP field for changes */
#define GPR25_LOCK_M7_APC_AC_R3_TOP     BIT(0)

/* APC start address of memory region-3 */
#define GPR25_M7_APC_AC_R3_TOP_MASK     BIT_FIELD(MASK(29), 3)
#define GPR25_M7_APC_AC_R3_TOP(value)   BIT_FIELD((value), 3)
#define GPR25_M7_APC_AC_R3_TOP_VALUE(reg) \
    FIELD_VALUE((reg), GPR25_M7_APC_AC_R3_TOP_MASK, 3)
/*------------------General Purpose Register 26-------------------------------*/
/* Select GPIO1 or GPIO6 function on the GPIO1/GPIO6 pads */
#define GPR26_GPIO_MUX1_GPIO_SEL_MASK   BIT_FIELD(MASK(32), 0)
#define GPR26_GPIO_MUX1_GPIO_SEL(value) BIT_FIELD((value), 0)
#define GPR26_GPIO_MUX1_GPIO_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR26_GPIO_MUX1_GPIO_SEL_MASK, 0)
/*------------------General Purpose Register 27-------------------------------*/
/* Select GPIO2 or GPIO7 function on the GPIO2/GPIO7 pads */
#define GPR27_GPIO_MUX2_GPIO_SEL_MASK   BIT_FIELD(MASK(32), 0)
#define GPR27_GPIO_MUX2_GPIO_SEL(value) BIT_FIELD((value), 0)
#define GPR27_GPIO_MUX2_GPIO_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR27_GPIO_MUX2_GPIO_SEL_MASK, 0)
/*------------------General Purpose Register 28-------------------------------*/
/* Select GPIO3 or GPIO8 function on the GPIO3/GPIO8 pads */
#define GPR28_GPIO_MUX3_GPIO_SEL_MASK   BIT_FIELD(MASK(32), 0)
#define GPR28_GPIO_MUX3_GPIO_SEL(value) BIT_FIELD((value), 0)
#define GPR28_GPIO_MUX3_GPIO_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR28_GPIO_MUX3_GPIO_SEL_MASK, 0)
/*------------------General Purpose Register 29-------------------------------*/
/* Select GPIO4 or GPIO9 function on the GPIO4/GPIO9 pads */
#define GPR29_GPIO_MUX4_GPIO_SEL_MASK   BIT_FIELD(MASK(32), 0)
#define GPR29_GPIO_MUX4_GPIO_SEL(value) BIT_FIELD((value), 0)
#define GPR29_GPIO_MUX4_GPIO_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR29_GPIO_MUX4_GPIO_SEL_MASK, 0)
/*------------------General Purpose Register 30-------------------------------*/
/* Start address of flexspi1 and flexspi2 */
#define GPR30_FLEXSPI_REMAP_ADDR_START_MASK \
    BIT_FIELD(MASK(20), 12)
#define GPR30_FLEXSPI_REMAP_ADDR_START(value) \
    BIT_FIELD((value), 12)
#define GPR30_FLEXSPI_REMAP_ADDR_START_VALUE(reg) \
    FIELD_VALUE((reg), GPR30_FLEXSPI_REMAP_ADDR_START_MASK, 12)
/*------------------General Purpose Register 31-------------------------------*/
/* End address of flexspi1 and flexspi2 */
#define GPR31_FLEXSPI_REMAP_ADDR_END_MASK \
    BIT_FIELD(MASK(20), 12)
#define GPR31_FLEXSPI_REMAP_ADDR_END(value) \
    BIT_FIELD((value), 12)
#define GPR31_FLEXSPI_REMAP_ADDR_END_VALUE(reg) \
    FIELD_VALUE((reg), GPR31_FLEXSPI_REMAP_ADDR_END_MASK, 12)
/*------------------General Purpose Register 32-------------------------------*/
/* Offset added to addresses remapped in the FLEXSPI window */
#define GPR32_FLEXSPI_REMAP_ADDR_OFFSET_MASK \
    BIT_FIELD(MASK(20), 12)
#define GPR32_FLEXSPI_REMAP_ADDR_OFFSET(value) \
    BIT_FIELD((value), 12)
#define GPR32_FLEXSPI_REMAP_ADDR_OFFSET_VALUE(reg) \
    FIELD_VALUE((reg), GPR32_FLEXSPI_REMAP_ADDR_OFFSET_MASK, 12)
/*------------------General Purpose Register 33-------------------------------*/
/* OCRAM2 TrustZone (TZ) enable */
#define GPR33_OCRAM2_TZ_EN              BIT(0)

/* OCRAM2 TrustZone secure-region start address, 4 KB granularity */
#define GPR33_OCRAM2_TZ_ADDR_MASK       BIT_FIELD(MASK(7), 1)
#define GPR33_OCRAM2_TZ_ADDR(value)     BIT_FIELD((value), 1)
#define GPR33_OCRAM2_TZ_ADDR_VALUE(reg) \
    FIELD_VALUE((reg), GPR33_OCRAM2_TZ_ADDR_MASK, 1)

/* Lock OCRAM2_TZ_EN field for changes */
#define GPR33_LOCK_OCRAM2_TZ_EN         BIT(16)

/* Lock OCRAM2_TZ_ADDR field for changes */
#define GPR33_LOCK_OCRAM2_TZ_ADDR_MASK  BIT_FIELD(MASK(7), 17)
#define GPR33_LOCK_OCRAM2_TZ_ADDR(value) \
    BIT_FIELD((value), 17)
#define GPR33_LOCK_OCRAM2_TZ_ADDR_VALUE(reg) \
    FIELD_VALUE((reg), GPR33_LOCK_OCRAM2_TZ_ADDR_MASK, 17)
/*------------------General Purpose Register 34-------------------------------*/
/* Boot pin select in SIP_TEST_MUX (requires QSPI_SIP_EN) */
#define GPR34_SIP_TEST_MUX_BOOT_PIN_SEL_MASK \
    BIT_FIELD(MASK(8), 0)
#define GPR34_SIP_TEST_MUX_BOOT_PIN_SEL(value) \
    BIT_FIELD((value), 0)
#define GPR34_SIP_TEST_MUX_BOOT_PIN_SEL_VALUE(reg) \
    FIELD_VALUE((reg), GPR34_SIP_TEST_MUX_BOOT_PIN_SEL_MASK, 0)

/* Enable SIP_TEST_MUX */
#define GPR34_SIP_TEST_MUX_QSPI_SIP_EN  BIT(8)
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_IMXRT_IMXRT106X_IOMUXC_GPR_DEFS_H_ */
