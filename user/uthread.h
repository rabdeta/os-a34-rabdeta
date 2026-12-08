#ifndef UTHREAD_H
#define UTHREAD_H

#define MAX_THREADS 8
#define STACK_SIZE 8192

// Thread API
void thread_init(void);
int thread_create(void (*fn)(void *), void *arg);
void thread_yield(void);
void thread_exit(void) __attribute__((noreturn));
int thread_join(int tid);
int thread_self(void);

// Mutex
struct mutex {
  int locked;
};

void mutex_init(struct mutex *m);
void mutex_lock(struct mutex *m);
void mutex_unlock(struct mutex *m);

#endif