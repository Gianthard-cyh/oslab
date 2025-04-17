#include "kernel/kalloc.h"
#include "kernel/printf.h"
#include "kernel/proc.h"
#include "kernel/trap.h"

extern char hello_str[];

int main() {
  printf("%s", hello_str);
  trapinit();
  // test_kalloc_and_kfree();
  // vminit();
  procinit();
  scheduler();
  panic("core panic");
  while (1)
    ;
}
