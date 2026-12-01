#include "types.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
  char *p;

  printf(1, "=== Memory statistics before allocation ===\n");
  memstats();

  p = sbrk(PGSIZE);
  if((int)p < 0){
    printf(1, "sbrk failed\n");
    exit();
  }
  printf(1, "Allocated memory at virtual address 0x%x\n", (uint)p);
  printf(1, "=== Memory statistics after allocation ===\n");
  memstats();

  if(sbrk(-PGSIZE) < 0){
    printf(1, "sbrk release failed\n");
    exit();
  }
  printf(1, "=== Memory statistics after release ===\n");
  memstats();

  exit();
}
