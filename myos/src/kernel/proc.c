#include "kernel/proc.h"
#include "common/defs.h"
#include "kernel/printf.h"
#include "kernel/syscall.h"
#include "kernel/trap.h"
#include "kernel/vm.h"
#include "kernel/kalloc.h"
#include "common/string.h"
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

void __attribute__((section(".text.proczero")))
proczero() {
  char s[] = "Process 0 running...";
  syscall3(SC_WRITE, (uint64_t)NULL, (uint64_t)s, sizeof(s));
}

void procinit() {
  LOG_INFO("Process init");
  initproc.upgtbl = kalloc();
  initproc.ustack = kalloc();
  if(!initproc.upgtbl) {
    panic("Failed to allocate memory for initproc's page table");
    return;
  }
  if(!initproc.ustack) {
    panic("Failed to allocate memory for initproc's user stack");
    return;
  }
  memset(initproc.upgtbl, 0, PGSIZE);
  memset(initproc.ustack, 0, PGSIZE);
  vmmap(initproc.upgtbl, 0x1000, (uint64_t)proczero, PGSIZE,PTE_R | PTE_X | PTE_U);
  vmmap(initproc.upgtbl, 0x2000, (uint64_t)initproc.ustack, PGSIZE,
        PTE_R | PTE_W | PTE_U);
  vmmap(initproc.upgtbl, TRAMPOLINE, (uint64_t)strap, PGSIZE,PTE_R | PTE_X);

  initframe.epc = (uint64_t)0x1000;
  initframe.sp = (uint64_t)0x2000 + PGSIZE;
  initproc.pid = 0;
  initproc.trapframe = &initframe;
}

void switchto(struct proc *p) { 
  void* sret_va = (void*)TRAMPOLINE + (uint64_t)sret - (uint64_t)strap;  
  ((void (*)(struct trapframe*, void*))sret_va)(p->trapframe,
    (void *)((8L << 60) | ((uint64_t)p->upgtbl >> 12)));
}

void scheduler() { switchto(&initproc); }
