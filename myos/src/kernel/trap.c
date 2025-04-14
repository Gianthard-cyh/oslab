#include <kernel/printf.h>
#include <stdint.h>

void strap();

void syscall_handler() { panic("syscall_handler not implemented."); }

void trap_handler() {
  uint64_t scause, sepc;
  asm volatile("csrr %0, scause" : "=r"(scause));
  asm volatile("csrr %0, sepc" : "=r"(sepc));

  if (scause == 8) {
    syscall_handler();
  } else {
    panic("Unknown trap from user mode");
  }
}

void trapinit() { asm volatile("csrw stvec, %0" : : "r"(strap)); }
