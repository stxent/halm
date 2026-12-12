/*
 * halm/core/cortex/armv7m/swo.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_CORE_CORTEX_SWO_H_
#error This header should not be included directly
#endif

#ifndef HALM_CORE_CORTEX_ARMV7M_SWO_H_
#define HALM_CORE_CORTEX_ARMV7M_SWO_H_
/*----------------------------------------------------------------------------*/
#include <xcore/interface.h>
#include <stdint.h>
/*----------------------------------------------------------------------------*/
extern const struct InterfaceClass * const Swo;

struct SwoConfig
{
  /** Mandatory: SWO baud rate. */
  uint32_t rate;
};

struct Swo
{
  struct Interface base;
  uint32_t rate;
};
/*----------------------------------------------------------------------------*/
#endif /* HALM_CORE_CORTEX_ARMV7M_SWO_H_ */
