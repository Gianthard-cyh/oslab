#include "kernel/trap.h"
#include "kernel/syscall.h"
#include "kernel/proc.h"
#include "kernel/trap.h"
#include <kernel/printf.h>
#include <stdint.h>

void strap();

void trap_handler() {
  uint64_t cause, status, epc, tval;

  struct trapframe *tf = myproc()->trapframe;
  cause = tf->cause;
  status = tf->status;
  epc = tf->epc;
  __asm__ volatile("csrr %0, stval" : "=r"(tval));

  if (cause == 8) {
    syscall_handler(tf);
    tf->epc += 4; // syscall handler returns to next instruction
  } else {
    printf(COLOR_RED "Unknown trap from user mode!\n" COLOR_RESET);
    printf(COLOR_RED "scause = 0x%lx\n" COLOR_RESET, cause);
    printf(COLOR_RED "sstatus = 0x%lx\n" COLOR_RESET, status);
    printf(COLOR_RED "stval   = 0x%lx\n" COLOR_RESET, tval);
    printf(COLOR_RED "sepc   = 0x%lx\n" COLOR_RESET, epc);
    panic("Unhandled trap");
  }
  SRET(myproc());
}

void trapinit() {
  LOG_INFO("trap init");
  asm volatile("csrw stvec, %0" : : "r"(TRAMPOLINE));
}
