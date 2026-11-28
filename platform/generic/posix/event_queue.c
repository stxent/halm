/*
 * event_queue.c
 * Copyright (C) 2020 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/irq.h>
#include <halm/platform/generic/event_queue.h>
#include <xcore/containers/tg_array.h>
#include <uv.h>
#include <stdlib.h>
/*----------------------------------------------------------------------------*/
struct WqTaskDescriptor
{
  void (*callback)(void *);
  void *argument;

  WqCounter count;

  struct
  {
    WqCounter max;
    WqCounter min;
    WqCounter total;
  } execution;

  struct
  {
    WqCounter max;
    WqCounter total;
  } latency;
};

struct Task
{
  uv_async_t handle;

  void (*callback)(void *);
  void *argument;

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  struct WqTaskDescriptor *info;
  WqCounter timestamp;
#endif
};

DEFINE_ARRAY(struct WqTaskDescriptor *, WqTaskInfo, wqTaskInfo)

struct EventQueue
{
  struct WorkQueue base;

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  WqCounter rejects;
  WqCounter timestamp;

  struct WqTaskDescriptor *pool;
  WqTaskInfoArray info;
#endif
};
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
static bool findTaskInfo(struct EventQueue *, const struct Task *, size_t *);
static int taskComparator(const struct WqTaskDescriptor *,
    const struct Task *);
#endif
/*----------------------------------------------------------------------------*/
static void onAsyncCallback(uv_async_t *);
static void onCloseCallback(uv_handle_t *);

static enum Result workQueueInit(void *object, const void *);
static enum Result workQueueAdd(void *, void (*)(void *), void *);
static enum Result workQueueStart(void *object);

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  static void workQueueDeinit(void *);
  static void workQueueProfile(void *, WqProfileCallback, void *, bool);
  static void workQueueStatistics(void *, struct WqInfo *);
#else
#  define workQueueDeinit nullptr
#  define workQueueProfile nullptr
#  define workQueueStatistics nullptr
#endif

static void workQueueStop(void *);
/*----------------------------------------------------------------------------*/
const struct WorkQueueClass * const EventQueue =
    &(const struct WorkQueueClass){
    .size = sizeof(struct EventQueue),
    .init = workQueueInit,
    .deinit = workQueueDeinit,

    .add = workQueueAdd,
    .profile = workQueueProfile,
    .statistics = workQueueStatistics,
    .start = workQueueStart,
    .stop = workQueueStop
};
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
static bool findTaskInfo(struct EventQueue *wq, const struct Task *task,
    size_t *index)
{
  WqTaskInfoArray * const info = &wq->info;
  size_t left = 0;
  size_t right = wqTaskInfoArraySize(info);

  while (left != right)
  {
    const size_t middle = (left + right) / 2;
    const struct WqTaskDescriptor * const current =
        *wqTaskInfoArrayAt(info, middle);
    const int result = taskComparator(current, task);

    if (result > 0)
    {
      right = middle;
    }
    else if (result < 0)
    {
      left = middle + 1;
    }
    else
    {
      *index = middle;
      return true;
    }
  }

  *index = left;
  return false;
}
#endif
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
static int taskComparator(const struct WqTaskDescriptor *a,
    const struct Task *b)
{
  if ((uintptr_t)a->callback > (uintptr_t)b->callback)
    return 1;
  if ((uintptr_t)a->callback < (uintptr_t)b->callback)
    return -1;

  if (a->argument == b->argument)
    return 0;
  else
    return ((uintptr_t)a->argument > (uintptr_t)b->argument) ? 1 : -1;
}
#endif
/*----------------------------------------------------------------------------*/
static void onAsyncCallback(uv_async_t *handle)
{
  struct Task * const task = uv_handle_get_data((uv_handle_t *)handle);

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  const WqCounter begin = wqGetTime();
#endif

  task->callback(task->argument);

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  const WqCounter end = wqGetTime();
  const WqCounter execution = end - begin;
  const WqCounter latency = begin - task->timestamp;

  if (task->info != nullptr)
  {
    /* Critical section begin */
    const IrqState state = irqSave();

    if (task->info->latency.max < latency)
      task->info->latency.max = latency;
    task->info->latency.total += latency;

    if (task->info->execution.min > execution)
      task->info->execution.min = execution;
    if (task->info->execution.max < execution)
      task->info->execution.max = execution;

    task->info->execution.total += execution;
    ++task->info->count;

    irqRestore(state);
    /* Critical section end */
  }
#endif

  uv_close((uv_handle_t *)handle, onCloseCallback);
}
/*----------------------------------------------------------------------------*/
static void onCloseCallback(uv_handle_t *handle)
{
  free(uv_handle_get_data((uv_handle_t *)handle));
}
/*----------------------------------------------------------------------------*/
static enum Result workQueueInit(void *object, const void *configBase)
{
  [[maybe_unused]] const struct EventQueueConfig * const config = configBase;
  [[maybe_unused]] struct EventQueue * const wq = object;

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  const size_t size = config != nullptr && config->size ? config->size : 1;

  wq->pool = malloc(sizeof(struct WqTaskDescriptor) * size);
  if (wq->pool == nullptr)
    return E_MEMORY;

  if (!wqTaskInfoArrayInit(&wq->info, size))
    return E_MEMORY;
#endif

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
static void workQueueDeinit(void *object)
{
  struct EventQueue * const wq = object;

  wqTaskInfoArrayDeinit(&wq->info);
  free(wq->pool);
}
#endif
/*----------------------------------------------------------------------------*/
static enum Result workQueueAdd(void *object, void (*callback)(void *),
    void *argument)
{
  [[maybe_unused]] struct EventQueue * const wq = object;

  if (callback == nullptr)
    return E_VALUE;

  struct Task * const task = malloc(sizeof(struct Task));
  if (task == nullptr)
    return E_MEMORY;

  if (uv_async_init(uv_default_loop(), &task->handle, onAsyncCallback) < 0)
  {
    free(task);
    return E_ERROR;
  }

  uv_handle_set_data((uv_handle_t *)&task->handle, task);
  task->callback = callback;
  task->argument = argument;

  if (uv_async_send(&task->handle) < 0)
  {
    free(task);
    return E_ERROR;
  }

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  /* Critical section begin */
  const IrqState state = irqSave();

  if (!wqTaskInfoArrayFull(&wq->info))
  {
    size_t index;

    if (!findTaskInfo(wq, task, &index))
    {
      task->info = &wq->pool[wqTaskInfoArraySize(&wq->info)];
      *task->info = (struct WqTaskDescriptor){
          .callback = callback,
          .argument = argument,
          .count = 0,
          .execution = {0, WQ_COUNTER_MAX, 0},
          .latency = {0, 0}
      };

      wqTaskInfoArrayInsert(&wq->info, index, task->info);
    }
    else
    {
      task->info = *wqTaskInfoArrayAt(&wq->info, index);
    }

    assert(task->info->callback == callback
        && task->info->argument == argument);
  }
  else
    ++wq->rejects;

  task->timestamp = wqGetTime();

  irqRestore(state);
  /* Critical section end */
#endif

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
static void workQueueProfile(void *object, WqProfileCallback callback,
    void *argument, bool clear)
{
  struct EventQueue * const wq = object;

  for (size_t index = 0; index < wqTaskInfoArraySize(&wq->info); ++index)
  {
    struct WqTaskDescriptor * const entry =
        *wqTaskInfoArrayAt(&wq->info, index);

    /* Critical section begin */
    const IrqState state = irqSave();

    const struct WqTaskInfo info = {
        .task = entry->callback,
        .count = entry->count,
        .execution = {
            entry->execution.max,
            entry->execution.min != WQ_COUNTER_MAX ? entry->execution.min : 0,
            entry->execution.total
        },
        .latency = {
            entry->latency.max,
            entry->latency.total
        }
    };

    if (clear)
    {
      entry->count = 0;
      entry->execution.max = 0;
      entry->execution.min = WQ_COUNTER_MAX;
      entry->execution.total = 0;
      entry->latency.max = 0;
      entry->latency.total = 0;
    }

    irqRestore(state);
    /* Critical section end */

    callback(argument, &info);
  }
}
#endif
/*----------------------------------------------------------------------------*/
static enum Result workQueueStart(void *object)
{
  [[maybe_unused]] struct EventQueue * const wq = object;

#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
  /* Critical section begin */
  const IrqState state = irqSave();

  wqTaskInfoArrayClear(&wq->info);
  wq->rejects = 0;
  wq->timestamp = wqGetTime();

  irqRestore(state);
  /* Critical section end */
#endif

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_PLATFORM_LINUX_EVENT_QUEUE_PROFILE
static void workQueueStatistics(void *object, struct WqInfo *statistics)
{
  struct EventQueue * const wq = object;

  statistics->loops = 0;
  statistics->rejects = wq->rejects;
  statistics->uptime = wqGetTime() - wq->timestamp;
  statistics->watermark = 0;
}
#endif
/*----------------------------------------------------------------------------*/
static void workQueueStop(void *)
{
}
