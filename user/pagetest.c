#include "types.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
  char *p;

  p = sbrk(PGSIZE);
  if((int)p < 0){
    printf(1, "sbrk failed\n");
    exit();
  }

  printf(1, "Before protection:\n");
  pageinfo((int)p);
  printf(1, "Setting writable page to read-only...\n");
  setreadonly((int)p);
  printf(1, "After protection change:\n");
  pageinfo((int)p);
  printf(1, "Attempting write to read-only page...\n");
  *p = 1;
  printf(1, "Write succeeded unexpectedly\n");

  exit();
}
