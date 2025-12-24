#include "kernel/kalloc.h"
#include "kernel/printf.h"
#include "kernel/proc.h"
#include "kernel/trap.h"
#include "kernel/vm.h"
#include "kernel/timer.h"
#include "kernel/ramfs.h"

extern char hello_str[];
extern char end[];

int main() {
  intr_off();
  printf("%s", hello_str);
  trapinit();
  kinit((void *)PGROUNDUP((uint64_t)end), (void *)PHYSTOP);
  // test_kalloc_and_kfree();
  kvminit();
  ramfs_init();
  procinit();
  timerinit();
  scheduler();
  panic("core panic");
  while (1)
    ;
}
