#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

void
show(char *label)
{
  struct vmstat st;

  if (vmstat(&st) < 0) {
    printf("vmstat failed\n");
    exit(1);
  }

  printf("\n%s\n", label);
  printf("sz: %lu\n", st.sz);
  printf("resident: %lu\n", st.resident);
  printf("lazy: %lu\n", st.lazy);
  printf("ptpages: %lu\n", st.ptpages);
  printf("freepages: %lu\n", st.freepages);
}

int
main(void)
{
  show("Before allocation");

  char *p = sbrklazy(3 * 4096);

  if (p == SBRK_ERROR)
    exit(1);

  show("After lazy allocation");

  p[0] = 'A';
  p[4096] = 'B';

  show("After touching two pages");

  exit(0);
}