/*
 * halm/platform/imxrt/flexram.h
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_IMXRT_FLEXRAM_H_
#define HALM_PLATFORM_IMXRT_FLEXRAM_H_
/*----------------------------------------------------------------------------*/
#include <stddef.h>
/*----------------------------------------------------------------------------*/
#define FLEXRAM_BANK_SIZE 32768
/*----------------------------------------------------------------------------*/
/**
 * Configure ownership of the FlexRAM banks for the requested regions.
 * Banks left unallocated by ITCM and DTCM are configured as OCRAM, starting
 * from Bank0; DTCM banks are allocated next, followed by ITCM banks.
 * @param itcmSize ITCM region size in bytes, multiple of 32 KB.
 * @param dtcmSize DTCM region size in bytes, multiple of 32 KB.
 */
void flexramSetupMemory(size_t itcmSize, size_t dtcmSize);
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_IMXRT_FLEXRAM_H_ */
