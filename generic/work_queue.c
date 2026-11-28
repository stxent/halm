/*
 * work_queue.c
 * Copyright (C) 2016, 2021 xent
 * Project is distributed under the terms of the MIT License
 */

#include <halm/generic/work_queue.h>
#include <halm/irq.h>
#include <halm/pm.h>
#include <xcore/asm.h>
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

#ifdef CONFIG_GENERIC_WQ_PROFILE
  struct WqTaskDescriptor *info;
  WqCounter timestamp;
#endif
};

DEFINE_ARRAY(struct WqTaskDescriptor *, WqTaskInfo, wqTaskInfo)
DEFINE_QUEUE(struct WqTask, WqTask, wqTask)

struct WorkQueueDefault
{
  struct WorkQueue base;
  WqTaskQueue tasks;

#ifdef CONFIG_GENERIC_WQ_PROFILE
  WqCounter rejects;
  WqCounter timestamp;
  size_t watermark;

  struct WqTaskDescriptor *pool;
  WqTaskInfoArray info;
#endif

#ifdef CONFIG_GENERIC_WQ_LOAD
  WqCounter loops;
  WqCounter previous;
#endif

#ifndef CONFIG_GENERIC_WQ_NONSTOP
  bool stop;
#endif
};
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_PROFILE
static bool findTaskInfo(struct WorkQueueDefault *, const struct WqTask *,
    size_t *);
static int taskComparator(const struct WqTaskDescriptor *,
    const struct WqTask *);
#endif
/*----------------------------------------------------------------------------*/
static enum Result workQueueInit(void *, const void *);
static enum Result workQueueAdd(void *, void (*)(void *), void *);
static enum Result workQueueStart(void *);

#if defined(CONFIG_GENERIC_WQ_PROFILE) || defined(CONFIG_GENERIC_WQ_LOAD)
  static void workQueueStatistics(void *, struct WqInfo *);
#else
#  define workQueueStatistics nullptr
#endif

#ifdef CONFIG_GENERIC_WQ_PROFILE
  static void workQueueProfile(void *, WqProfileCallback, void *, bool);
#else
#  define workQueueProfile nullptr
#endif

#ifndef CONFIG_GENERIC_WQ_NONSTOP
  static void workQueueDeinit(void *);
  static void workQueueStop(void *);
#  define WQ_RUNNING(object) ((object)->stop == false)
#else
#  define workQueueDeinit deletedDestructorTrap
#  define workQueueStop nullptr
#  define WQ_RUNNING(object) (true)
#endif
/*----------------------------------------------------------------------------*/
const struct WorkQueueClass * const WorkQueue =
    &(const struct WorkQueueClass){
    .size = sizeof(struct WorkQueueDefault),
    .init = workQueueInit,
    .deinit = workQueueDeinit,

    .add = workQueueAdd,
    .profile = workQueueProfile,
    .statistics = workQueueStatistics,
    .start = workQueueStart,
    .stop = workQueueStop
};
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_PROFILE
static bool findTaskInfo(struct WorkQueueDefault *wq, const struct WqTask *task,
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
#ifdef CONFIG_GENERIC_WQ_PROFILE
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
  const struct WorkQueueConfig * const config = configBase;
  assert(config != nullptr);
  assert(config->size);

  struct WorkQueueDefault * const wq = object;

#ifdef CONFIG_GENERIC_WQ_PROFILE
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
#ifndef CONFIG_GENERIC_WQ_NONSTOP
static void workQueueDeinit(void *object)
{
  struct WorkQueueDefault * const wq = object;

  wqStop(wq);
  wqTaskQueueDeinit(&wq->tasks);

#ifdef CONFIG_GENERIC_WQ_PROFILE
  wqTaskInfoArrayDeinit(&wq->info);
  free(wq->pool);
#endif /* CONFIG_GENERIC_WQ_PROFILE */
}
#endif /* CONFIG_GENERIC_WQ_NONSTOP */
/*----------------------------------------------------------------------------*/
static enum Result workQueueAdd(void *object, void (*callback)(void *),
    void *argument)
{
  assert(callback != nullptr);

  struct WorkQueueDefault * const wq = object;
  enum Result res = E_FULL;

  /* Critical section begin */
  const IrqState state = irqSave();

  if (!wqTaskQueueFull(&wq->tasks))
  {
#ifdef CONFIG_GENERIC_WQ_PROFILE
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
#else
    const struct WqTask task = {
        .callback = callback,
        .argument = argument
    };

    wqTaskQueuePushBack(&wq->tasks, task);
    res = E_OK;
#endif
  }

#ifdef CONFIG_GENERIC_WQ_UNIQUE_PROFILE
  if (res != E_OK)
    ++wq->rejects;
#endif

  irqRestore(state);
  /* Critical section end */

  return res;
}
/*----------------------------------------------------------------------------*/
#ifdef CONFIG_GENERIC_WQ_PROFILE
static void workQueueProfile(void *object, WqProfileCallback callback,
    void *argument, bool clear)
{
  struct WorkQueueDefault * const wq = object;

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
  struct WorkQueueDefault * const wq = object;
  IrqState state;

#ifndef CONFIG_GENERIC_WQ_NONSTOP
  wq->stop = false;
#endif

#ifdef CONFIG_GENERIC_WQ_PROFILE
  /* Critical section begin */
  state = irqSave();

  wqTaskInfoArrayClear(&wq->info);
  wq->rejects = 0;
  wq->watermark = 0;
  wq->timestamp = wqGetTime();

  irqRestore(state);
  /* Critical section end */
#endif

#ifdef CONFIG_GENERIC_WQ_LOAD
  wq->loops = 0;
  wq->previous = 0;
#endif

  while (WQ_RUNNING(wq))
  {
#if defined(CONFIG_GENERIC_WQ_PM) && !defined(CONFIG_GENERIC_WQ_LOAD)
    /*
     * Disable interrupts to avoid entering sleep mode when interrupt is fired
     * between size comparison and sleep instruction.
     */
    state = irqSave();
    if (wqTaskQueueEmpty(&wq->tasks))
      pmChangeState(PM_SLEEP);
    irqRestore(state);
#endif

#ifdef CONFIG_GENERIC_WQ_LOAD
    ++wq->loops;
#endif

    /* Reload queue size */
    barrier();

    while (!wqTaskQueueEmpty(&wq->tasks))
    {
      const struct WqTask task = wqTaskQueueFront(&wq->tasks);

#ifdef CONFIG_GENERIC_WQ_PROFILE
      const WqCounter begin = wqGetTime();
#endif

      /* Critical section begin */
      state = irqSave();
      wqTaskQueuePopFront(&wq->tasks);
      irqRestore(state);
      /* Critical section end */

      task.callback(task.argument);

#ifdef CONFIG_GENERIC_WQ_PROFILE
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

  return E_OK;
}
/*----------------------------------------------------------------------------*/
#if defined(CONFIG_GENERIC_WQ_PROFILE) || defined(CONFIG_GENERIC_WQ_LOAD)
static void workQueueStatistics(void *object, struct WqInfo *statistics)
{
  struct WorkQueueDefault * const wq = object;

#ifdef CONFIG_GENERIC_WQ_PROFILE
  statistics->rejects = wq->rejects;
  statistics->uptime = wqGetTime() - wq->timestamp;
  statistics->watermark = wq->watermark;
#else
  statistics->rejects = 0;
  statistics->uptime = 0;
  statistics->watermark = 0;
#endif

#ifdef CONFIG_GENERIC_WQ_LOAD
  const WqCounter loops = wq->loops;

  statistics->loops = loops - wq->previous;
  wq->previous = loops;
#else
  statistics->loops = 0;
#endif
}
#endif
/*----------------------------------------------------------------------------*/
#ifndef CONFIG_GENERIC_WQ_NONSTOP
static void workQueueStop(void *object)
{
  struct WorkQueueDefault * const wq = object;
  wq->stop = true;
}
#endif
