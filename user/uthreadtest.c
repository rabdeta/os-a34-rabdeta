#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

void
worker(void *arg)
{
  for (int i = 0; i < 3; i++) {
    printf("Thread %d: iteration %d\n",
           thread_self(), i);

    thread_yield();
  }
}

int
main(void)
{
  thread_init();

  int t1 = thread_create(worker, 0);
  int t2 = thread_create(worker, 0);

  if (t1 < 0 || t2 < 0) {
    printf("Thread creation failed\n");
    exit(1);
  }

  printf("Main thread: %d\n", thread_self());

  if (thread_join(t1) < 0 ||
      thread_join(t2) < 0) {
    printf("Join failed\n");
    exit(1);
  }

  printf("All threads completed successfully\n");

  exit(0);
}