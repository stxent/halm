/*
 * halm/platform/generic/event_queue.h
 * Copyright (C) 2020 xent
 * Project is distributed under the terms of the MIT License
 */

#ifndef HALM_PLATFORM_GENERIC_EVENT_QUEUE_H_
#define HALM_PLATFORM_GENERIC_EVENT_QUEUE_H_
/*----------------------------------------------------------------------------*/
#include <halm/wq.h>
/*----------------------------------------------------------------------------*/
extern const struct WorkQueueClass * const EventQueue;

struct EventQueueConfig
{
  /**
   * Optional: Number of cached task descriptors in the profiling
   * metadata array. Leave as zero when profiling is disabled.
   */
  size_t size;
};
/*----------------------------------------------------------------------------*/
#endif /* HALM_PLATFORM_GENERIC_EVENT_QUEUE_H_ */
