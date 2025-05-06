#include "kernel/trap.h"
#include "kernel/syscall.h"
#include <kernel/printf.h>
#include <stdint.h>

void strap();

void trap_handler(struct trapframe *tf) {
  uint64_t satp, scause, sepc, stval;
  asm volatile("csrr %0, satp" : "=r"(satp));
  asm volatile("csrr %0, scause" : "=r"(scause));
  asm volatile("csrr %0, sepc" : "=r"(sepc));
  asm volatile("csrr %0, stval" : "=r"(stval));

  if (scause == 8) {
    syscall_handler(tf);
  } else {
    printf(COLOR_RED "Unknown trap from user mode!\n" COLOR_RESET);
    printf(COLOR_RED "satp   = 0x%lx\n" COLOR_RESET, satp);
    printf(COLOR_RED "scause = 0x%lx\n" COLOR_RESET, scause);
    printf(COLOR_RED "sepc   = 0x%lx\n" COLOR_RESET, sepc);
    printf(COLOR_RED "stval  = 0x%lx\n" COLOR_RESET, stval);
    panic("Unhandled trap");
  }
}

void trapinit() {
  LOG_INFO("trap init");
  asm volatile("csrw stvec, %0" : : "r"(TRAMPOLINE));
}
