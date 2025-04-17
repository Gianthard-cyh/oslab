#include "kernel/proc.h"
#include "common/defs.h"
#include "kernel/printf.h"
#include "kernel/syscall.h"
#include "kernel/trap.h"
#include "stdint.h"
#include <stdint.h>

struct proc proc[MAX_PROC];
static struct proc initproc;
static struct trapframe initframe;
static uint8_t userstack[4096];

uint64_t syscall3(uint64_t n, uint64_t a0, uint64_t a1, uint64_t a2) {
  register uint64_t x0 asm("a0") = a0;
  register uint64_t x1 asm("a1") = a1;
  register uint64_t x2 asm("a2") = a2;
  register uint64_t x7 asm("a7") = n;
  asm volatile("ecall" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x7) : "memory");
  return x0;
}

void proczero() {
  char s[] = "Process 0 running...";
  syscall3(SC_WRITE, (uint64_t)NULL, (uint64_t)s, sizeof(s));
}

void procinit() {
  LOG_INFO("Process init");
  initframe.epc = (uint64_t)proczero;
  initframe.sp = (uint64_t)userstack;
  initproc.pid = 0;
  initproc.trapframe = &initframe;
}

void switchto(struct proc *p) { sret(p->trapframe); }

void scheduler() { switchto(&initproc); }
