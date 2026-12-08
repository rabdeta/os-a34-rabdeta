#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

static struct mutex lock;
static int counter = 0;

void
worker(void *arg)
{
  for (int i = 0; i < 100; i++) {
    mutex_lock(&lock);

    int temp = counter;
    thread_yield();
    counter = temp + 1;

    mutex_unlock(&lock);
    thread_yield();
  }
}

int
main(void)
{
  thread_init();
  mutex_init(&lock);

  int t1 = thread_create(worker, 0);
  int t2 = thread_create(worker, 0);

  if (t1 < 0 || t2 < 0)
    exit(1);

  thread_join(t1);
  thread_join(t2);

  printf("Expected counter: 200\n");
  printf("Actual counter: %d\n", counter);

  if (counter == 200) {
    printf("Mutex test PASSED\n");
    exit(0);
  }

  printf("Mutex test FAILED\n");
  exit(1);
}