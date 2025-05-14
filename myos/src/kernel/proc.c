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
