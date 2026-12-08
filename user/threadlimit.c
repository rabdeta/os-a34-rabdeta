#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

void
worker(void *arg)
{
  thread_yield();
}

int
main(void)
{
  thread_init();

  int tids[7];

  for (int i = 0; i < 7; i++) {
    tids[i] = thread_create(worker, 0);

    if (tids[i] != i + 1) {
      printf("Thread creation FAILED\n");
      exit(1);
    }
  }

  if (thread_create(worker, 0) != -1) {
    printf("Thread capacity FAILED\n");
    exit(1);
  }

  printf("Thread capacity PASSED\n");

  for (int i = 0; i < 7; i++) {
    if (thread_join(tids[i]) != 0) {
      printf("Thread join FAILED\n");
      exit(1);
    }
  }

  printf("Thread join PASSED\n");

  int tid = thread_create(worker, 0);

  if (tid != 1 || thread_join(tid) != 0) {
    printf("Thread slot reuse FAILED\n");
    exit(1);
  }

  printf("Thread slot reuse PASSED\n");

  if (thread_join(-1) != -1 ||
      thread_join(8) != -1 ||
      thread_join(0) != -1 ||
      thread_join(1) != -1) {
    printf("Invalid join FAILED\n");
    exit(1);
  }

  printf("Invalid join PASSED\n");
  printf("All edge-case tests PASSED\n");

  exit(0);
}