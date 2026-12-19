/*
 * flexram.c
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/platform/imxrt/flexram.h>
#include <halm/platform/imxrt/imxrt106x/iomuxc_gpr_defs.h>
#include <halm/platform/platform_defs.h>
#include <xcore/accel.h>
#include <xcore/memory.h>
#include <assert.h>
/*----------------------------------------------------------------------------*/
#define FLEXRAM_BANK_COUNT  CONFIG_PLATFORM_IMXRT_OCRAM1_SIZE
#define FLEXRAM_TOTAL_SIZE  (FLEXRAM_BANK_COUNT * FLEXRAM_BANK_SIZE)
/*----------------------------------------------------------------------------*/
void flexramSetupMemory(size_t itcmSize, size_t dtcmSize)
{
  const unsigned int itcmBanks = itcmSize / FLEXRAM_BANK_SIZE;
  const unsigned int dtcmBanks = dtcmSize / FLEXRAM_BANK_SIZE;
  uint32_t bankConfig = 0;
  uint32_t sizeConfig = IMX_IOMUXC_GPR->GPR[14]
      & ~(GPR14_CM7_CFGITCMSZ_MASK | GPR14_CM7_CFGDTCMSZ_MASK);

  assert((itcmSize & (FLEXRAM_BANK_SIZE - 1)) == 0);
  assert((dtcmSize & (FLEXRAM_BANK_SIZE - 1)) == 0);
  assert(itcmBanks + dtcmBanks <= FLEXRAM_BANK_COUNT);

  if (itcmSize)
  {
    const unsigned int pow = 22 - countLeadingZeros32(itcmSize - 1);
    sizeConfig |= GPR14_CM7_CFGITCMSZ(pow + 1);
  }
  if (dtcmSize)
  {
    const unsigned int pow = 22 - countLeadingZeros32(dtcmSize - 1);
    sizeConfig |= GPR14_CM7_CFGDTCMSZ(pow + 1);
  }

  /* Set GPR14 first to update the CPU window sizes */
  IMX_IOMUXC_GPR->GPR[14] = sizeConfig;

  /* Assign banks starting from Bank0: OCRAM first, then DTCM, then ITCM */
  for (unsigned int bank = 0; bank < FLEXRAM_BANK_COUNT; ++bank)
  {
    if (bank >= FLEXRAM_BANK_COUNT - itcmBanks)
      bankConfig |= BANK_CFG_ITCM << (2 * bank);
    else if (bank >= FLEXRAM_BANK_COUNT - itcmBanks - dtcmBanks)
      bankConfig |= BANK_CFG_DTCM << (2 * bank);
    else
      bankConfig |= BANK_CFG_OCRAM << (2 * bank);
  }

  IMX_IOMUXC_GPR->GPR[17] = GPR17_FLEXRAM_BANK_CFG(bankConfig);

  /* A TCM must stay disabled out of reset when it has no banks */
  uint32_t initControl = IMX_IOMUXC_GPR->GPR[16];

  if (itcmBanks != 0)
    initControl |= GPR16_INIT_ITCM_EN;
  else
    initControl &= ~GPR16_INIT_ITCM_EN;

  if (dtcmBanks != 0)
    initControl |= GPR16_INIT_DTCM_EN;
  else
    initControl &= ~GPR16_INIT_DTCM_EN;

  IMX_IOMUXC_GPR->GPR[16] = initControl;

  /* Switch the bank configuration source from fuses to the GPR17 value */
  IMX_IOMUXC_GPR->GPR[16] = initControl | GPR16_FLEXRAM_BANK_CFG_SEL;

  /* Pipeline flush and memory barriers before touching stack or DTCM */
  __dsb();
  __isb();
}
