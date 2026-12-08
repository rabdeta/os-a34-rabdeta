#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

#define UNUSED   0
#define RUNNABLE 1
#define RUNNING  2
#define EXITED   3

struct thread_context {
  uint64 ra;
  uint64 sp;
  uint64 s0;
  uint64 s1;
  uint64 s2;
  uint64 s3;
  uint64 s4;
  uint64 s5;
  uint64 s6;
  uint64 s7;
  uint64 s8;
  uint64 s9;
  uint64 s10;
  uint64 s11;
};

struct thread {
  int state;
  int tid;
  struct thread_context context;
  char stack[STACK_SIZE] __attribute__((aligned(16)));
  void (*fn)(void *);
  void *arg;
};

static struct thread threads[MAX_THREADS];
static int current_tid;

extern void thread_switch(struct thread_context *old,
                          struct thread_context *new);


void
thread_init(void)
{
  memset(threads, 0, sizeof(threads));

  current_tid = 0;
  threads[0].tid = 0;
  threads[0].state = RUNNING;
}

static void
thread_start(void)
{
  struct thread *t = &threads[current_tid];

  t->fn(t->arg);

  thread_exit();
}

int
thread_create(void (*fn)(void *), void *arg)
{
  for (int i = 1; i < MAX_THREADS; i++) {
    if (threads[i].state == UNUSED) {
      struct thread *t = &threads[i];

      memset(&t->context, 0, sizeof(t->context));

      t->tid = i;
      t->fn = fn;
      t->arg = arg;

      t->context.ra = (uint64)thread_start;
      t->context.sp = (uint64)(t->stack + STACK_SIZE);
      t->context.sp &= ~((uint64)15);

      t->state = RUNNABLE;

      return i;
    }
  }

  return -1;
}

void
thread_yield(void)
{
  int old = current_tid;

  for (int i = 1; i < MAX_THREADS; i++) {
    int next = (old + i) % MAX_THREADS;

    if (threads[next].state == RUNNABLE) {
      threads[old].state = RUNNABLE;
      threads[next].state = RUNNING;

      current_tid = next;

      thread_switch(&threads[old].context,
                    &threads[next].context);

      return;
    }
  }
}

void
thread_exit(void)
{
  int old = current_tid;

  threads[old].state = EXITED;

  for (int i = 1; i < MAX_THREADS; i++) {
    int next = (old + i) % MAX_THREADS;

    if (threads[next].state == RUNNABLE) {
      threads[next].state = RUNNING;
      current_tid = next;

      thread_switch(&threads[old].context,
                    &threads[next].context);
    }
  }

  exit(0);
}

int
thread_join(int tid)
{
  if (tid < 0 || tid >= MAX_THREADS ||
      tid == current_tid ||
      threads[tid].state == UNUSED)
    return -1;

  while (threads[tid].state != EXITED) {
    thread_yield();

    if (threads[tid].state == UNUSED)
      return -1;
  }

  threads[tid].state = UNUSED;

  return 0;
}

int
thread_self(void)
{
  return current_tid;
}

void
mutex_init(struct mutex *m)
{
  m->locked = 0;
}

void
mutex_lock(struct mutex *m)
{
  while (__sync_lock_test_and_set(&m->locked, 1))
    thread_yield();
}

void
mutex_unlock(struct mutex *m)
{
  __sync_lock_release(&m->locked);
}