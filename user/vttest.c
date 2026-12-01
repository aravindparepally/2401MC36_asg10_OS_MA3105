#include "types.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
  char *p;
  int va1, va2, va3;

  p = sbrk(2 * PGSIZE);
  if((int)p < 0){
    printf(1, "sbrk failed\n");
    exit();
  }

  va1 = (int)p;
  va2 = (int)(p + PGSIZE / 2);
  va3 = (int)(p + PGSIZE);

  printf(1, "Allocated memory at 0x%x\n", (uint)p);
  printf(1, "vtop(0x%x) = 0x%x\n", va1, vtop(va1));
  printf(1, "vtop(0x%x) = 0x%x\n", va2, vtop(va2));
  printf(1, "vtop(0x%x) = 0x%x\n", va3, vtop(va3));
  printf(1, "vtop(0x%x) = 0x%x\n", 0x40000000, vtop(0x40000000));

  if(sbrk(-2 * PGSIZE) < 0)
    printf(1, "Failed to release memory\n");

  exit();
}
