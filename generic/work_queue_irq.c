/*
 * work_queue_irq.c
 * Copyright (C) 2020, 2021 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/generic/work_queue_irq.h>
#include <xcore/containers/tg_array.h>
#include <xcore/containers/tg_queue.h>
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

struct WqTask
{
  void (*callback)(void *);
  void *argument;

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  struct WqTaskDescriptor *info;
  WqCounter timestamp;
#endif
};

DEFINE_ARRAY(struct WqTaskDescriptor *, WqTaskInfo, wqTaskInfo)
DEFINE_QUEUE(struct WqTask, WqTask, wqTask)

struct WorkQueueIrq
{
  struct WorkQueue base;

  WqTaskQueue tasks;
  IrqNumber irq;

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  WqCounter rejects;
  WqCounter timestamp;
  size_t watermark;

  struct WqTaskDescriptor *pool;
  WqTaskInfoArray info;
#endif
};
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
static bool findTaskInfo(struct WorkQueueIrq *, const struct WqTask *,
    size_t *);
static int taskComparator(const struct WqTaskDescriptor *,
    const struct WqTask *);
#endif
/*----------------------------------------------------------------------------*/
static enum Result workQueueInit(void *, const void *);
static enum Result workQueueAdd(void *, void (*)(void *), void *);
static enum Result workQueueStart(void *);

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  static void workQueueProfile(void *, WqProfileCallback, void *, bool);
  static void workQueueStatistics(void *, struct WqInfo *);
#else
#  define workQueueProfile nullptr
#  define workQueueStatistics nullptr
#endif

#ifndef CONFIG_GENERIC_WQ_IRQ_NONSTOP
  static void workQueueDeinit(void *);
  static void workQueueStop(void *);
#else
#  define workQueueDeinit deletedDestructorTrap
#  define workQueueStop nullptr
#endif
/*----------------------------------------------------------------------------*/
const struct WorkQueueClass * const WorkQueueIrq =
    &(const struct WorkQueueClass){
    .size = sizeof(struct WorkQueueIrq),
    .init = workQueueInit,
    .deinit = workQueueDeinit,

    .add = workQueueAdd,
    .profile = workQueueProfile,
    .statistics = workQueueStatistics,
    .start = workQueueStart,
    .stop = workQueueStop
};
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
static bool findTaskInfo(struct WorkQueueIrq *wq, const struct WqTask *task,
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
#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
static int taskComparator(const struct WqTaskDescriptor *a,
    const struct WqTask *b)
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
static enum Result workQueueInit(void *object, const void *configBase)
{
  const struct WorkQueueIrqConfig * const config = configBase;
  assert(config != nullptr);
  assert(config->size);

  struct WorkQueueIrq * const wq = object;

  irqSetPriority(config->irq, config->priority);
  wq->irq = config->irq;

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  wq->pool = malloc(sizeof(struct WqTaskDescriptor) * config->size);
  if (wq->pool == nullptr)
    return E_MEMORY;

  if (!wqTaskInfoArrayInit(&wq->info, config->size))
    return E_MEMORY;
#endif

  if (!wqTaskQueueInit(&wq->tasks, config->size))
    return E_MEMORY;

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifndef CONFIG_GENERIC_WQ_IRQ_NONSTOP
static void workQueueDeinit(void *object)
{
  struct WorkQueueIrq * const wq = object;

  wqStop(wq);
  wqTaskQueueDeinit(&wq->tasks);

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  wqTaskInfoArrayDeinit(&wq->info);
  free(wq->pool);
#endif /* CONFIG_GENERIC_WQ_IRQ_PROFILE */
}
#endif /* CONFIG_GENERIC_WQ_IRQ_NONSTOP */
/*----------------------------------------------------------------------------*/
static enum Result workQueueAdd(void *object, void (*callback)(void *),
    void *argument)
{
  assert(callback != nullptr);

  struct WorkQueueIrq * const wq = object;
  enum Result res = E_FULL;

  /* Critical section begin */
  const IrqState state = irqSave();

  if (!wqTaskQueueFull(&wq->tasks))
  {
#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
    if (!wqTaskInfoArrayFull(&wq->info))
    {
      struct WqTask task = {
          .callback = callback,
          .argument = argument,
          .info = nullptr,
          .timestamp = wqGetTime()
      };

      const size_t watermark = wqTaskQueueSize(&wq->tasks) + 1;
      size_t index;

      if (!findTaskInfo(wq, &task, &index))
      {
        if (!wqTaskInfoArrayFull(&wq->info))
        {
          task.info = &wq->pool[wqTaskInfoArraySize(&wq->info)];
          *task.info = (struct WqTaskDescriptor){
              .callback = callback,
              .argument = argument,
              .count = 0,
              .execution = {0, WQ_COUNTER_MAX, 0},
              .latency = {0, 0}
          };

          wqTaskInfoArrayInsert(&wq->info, index, task.info);
        }
      }
      else
      {
        task.info = *wqTaskInfoArrayAt(&wq->info, index);
      }

      if (task.info != nullptr)
      {
        assert(task.info->callback == callback
            && task.info->argument == argument);

        if (wq->watermark < watermark)
          wq->watermark = watermark;

        wqTaskQueuePushBack(&wq->tasks, task);
        res = E_OK;
      }
    }
#else
    const struct WqTask task = {
        .callback = callback,
        .argument = argument
    };

    wqTaskQueuePushBack(&wq->tasks, task);
    res = E_OK;
#endif
  }

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  if (res != E_OK)
    ++wq->rejects;
#endif

  irqRestore(state);
  /* Critical section end */

  if (res == E_OK)
    irqSetPending(wq->irq);
  return res;
}
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
static void workQueueProfile(void *object, WqProfileCallback callback,
    void *argument, bool clear)
{
  struct WorkQueueIrq * const wq = object;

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
  struct WorkQueueIrq * const wq = object;

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
  /* Critical section begin */
  const IrqState state = irqSave();

  wqTaskInfoArrayClear(&wq->info);
  wq->rejects = 0;
  wq->watermark = 0;
  wq->timestamp = wqGetTime();

  irqRestore(state);
  /* Critical section end */
#endif

  irqEnable(wq->irq);
  return E_OK;
}
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
static void workQueueStatistics(void *object, struct WqInfo *statistics)
{
  struct WorkQueueIrq * const wq = object;

  statistics->loops = 0;
  statistics->rejects = wq->rejects;
  statistics->uptime = wqGetTime() - wq->timestamp;
  statistics->watermark = wq->watermark;
}
#endif
/*----------------------------------------------------------------------------*/
#ifndef CONFIG_GENERIC_WQ_IRQ_NONSTOP
static void workQueueStop(void *object)
{
  struct WorkQueueIrq * const wq = object;
  irqDisable(wq->irq);
}
#endif
/*----------------------------------------------------------------------------*/
void wqIrqUpdate(void *object)
{
  struct WorkQueueIrq * const wq = object;

  while (!wqTaskQueueEmpty(&wq->tasks))
  {
    const struct WqTask task = wqTaskQueueFront(&wq->tasks);
    IrqState state;

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
    const WqCounter begin = wqGetTime();
#endif

    /* Critical section begin */
    state = irqSave();
    wqTaskQueuePopFront(&wq->tasks);
    irqRestore(state);
    /* Critical section end */

    task.callback(task.argument);

#ifdef CONFIG_GENERIC_WQ_IRQ_PROFILE
    const WqCounter end = wqGetTime();
    const WqCounter execution = end - begin;
    const WqCounter latency = begin - task.timestamp;

    /* Critical section begin */
    state = irqSave();

    if (task.info->latency.max < latency)
      task.info->latency.max = latency;
    task.info->latency.total += latency;

    if (task.info->execution.min > execution)
      task.info->execution.min = execution;
    if (task.info->execution.max < execution)
      task.info->execution.max = execution;

    task.info->execution.total += execution;
    ++task.info->count;

    irqRestore(state);
    /* Critical section end */
#endif
  }
}
