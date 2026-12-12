/*
 * system.c
 * Copyright (C) 2020 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/platform/lpc/system.h>
#include <halm/platform/lpc/system_defs.h>
/*----------------------------------------------------------------------------*/
unsigned int sysFlashLatency(void)
{
  return FLASHCFG_FLASHTIM_VALUE(LPC_FMC->FLASHCFG) + 1;
}
/*----------------------------------------------------------------------------*/
unsigned int sysFlashLatencyFromFrequency(uint32_t frequency)
{
  if (frequency <= 25000000)
    return 1;
  if (frequency <= 55000000)
    return 2;
  return 3;
}
/*----------------------------------------------------------------------------*/
/**
 * Set the flash access time.
 *
 * Possible values and recommended operating frequencies:
 * - 1 clock cycle: up to 25 MHz.
 * - 2 clock cycles: up to 55 MHz.
 * - 3 clock cycles: up to 72 MHz.
 *
 * @param value Flash access time in CPU clocks.
 */
void sysFlashLatencyUpdate(unsigned int value)
{
  LPC_FMC->FLASHCFG = (LPC_FMC->FLASHCFG & ~FLASHCFG_FLASHTIM_MASK)
      | FLASHCFG_FLASHTIM(value - 1);
}
/*----------------------------------------------------------------------------*/
void sysFlashLatencyReset(void)
{
  /* Set safe latency settings */
  sysFlashLatencyUpdate(3);
}
/*----------------------------------------------------------------------------*/
void traceOutputEnable(void)
{
  /*
   * The ARM trace clock is fed through a divider that disables
   * the clock when set to zero. Divide the main clock by one.
   */
  LPC_SYSCON->TRACECLKDIV = TRACECLKDIV_DIV(1);
}
