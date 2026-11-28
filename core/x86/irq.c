/*
 * irq.c
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/irq.h>
#include <xcore/os/mutex.h>
#include <assert.h>
/*----------------------------------------------------------------------------*/
struct Mutex globalLibraryLock;
/*----------------------------------------------------------------------------*/
[[gnu::constructor]] static void gllMutexInit(void);
/*----------------------------------------------------------------------------*/
void irqRestore(IrqState)
{
  mutexUnlock(&globalLibraryLock);
}
/*----------------------------------------------------------------------------*/
IrqState irqSave(void)
{
  mutexLock(&globalLibraryLock);
  return 0;
}
/*----------------------------------------------------------------------------*/
static void gllMutexInit(void)
{
  [[maybe_unused]] const enum Result res = mutexInit(&globalLibraryLock);
  assert(res == E_OK);
}
