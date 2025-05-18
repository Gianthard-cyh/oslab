#include "kernel/proc.h"
#include "common/defs.h"
#include "kernel/printf.h"
#include "kernel/syscall.h"
#include "kernel/trap.h"
#include "kernel/kalloc.h"
#include "common/string.h"
#include "stdint.h"
#include <stdint.h>

struct proc proc[MAX_PROC];
void* kernel_stacks[MAX_PROC];

struct proc* initproc;
struct proc* currentproc;
static uint8_t userstack[4096];

#define SYSCALL3(n, a0, a1, a2)                          \
({                                                       \
    register uint64_t x0 asm("a0") = (uint64_t)(a0);     \
    register uint64_t x1 asm("a1") = (uint64_t)(a1);     \
    register uint64_t x2 asm("a2") = (uint64_t)(a2);     \
    register uint64_t x7 asm("a7") = (uint64_t)(n);      \
    asm volatile ("ecall"                                \
                  : "+r"(x0)                             \
                  : "r"(x1), "r"(x2), "r"(x7)            \
                  : "memory");                           \
    x0;                                                  \
})


void __attribute__((section(".text.proczero")))
proczero() {
  SYSCALL3(SC_WRITE, 0, (uint64_t)userstack, 10);
  SYSCALL3(SC_EXIT, 0, 0, 0);
}

void mapkstacks() {
  for (int i = 0; i < MAX_PROC; i++) {
    kernel_stacks[i] = kalloc();
    if (!kernel_stacks[i]) {
      panic("Failed to allocate kernel stack");
      return;
    }
    memset(kernel_stacks[i], 0, KSTACK_SIZE);
    vmmap(kpagetable, KSTACK_TOP(i), (uint64_t)kernel_stacks[i], KSTACK_SIZE,
          PTE_R | PTE_W);
  }
  __asm__ volatile("sfence.vma");
}

void procinit() {
  LOG_INFO("Process init");
  mapkstacks();
  
  initproc=&proc[0];

  struct trapframe* tf = (struct trapframe*)KSTACK_BOTTOM(0) - 1;
  tf->epc = (uint64_t)0x1000;
  tf->sp = (uint64_t)0x2000 + PGSIZE;
  tf->kernel_satp = SATP(kpagetable);
  tf->kernel_sp = KSTACK_BOTTOM(0)-sizeof(struct trapframe);
  tf->kernel_traphandler = (uint64_t)trap_handler;

  initproc->pid = 0;
  initproc->state = READY;
  initproc->trapframe = tf;
  initproc->upgtbl = kalloc();
  initproc->ustack = kalloc();

  if(!initproc->upgtbl) {
    panic("Failed to allocate memory for initproc's page table");
    return;
  }
  if(!initproc->ustack) {
    panic("Failed to allocate memory for initproc's user stack");
    return;
  }

  memset(initproc->upgtbl, 0, PGSIZE);
  memset(initproc->ustack, 0, PGSIZE);

  char hellostr[] = "helloproc0";
  memcpy((void*)initproc->ustack, hellostr, sizeof(hellostr));

  vmmap(initproc->upgtbl, 0x1000, (uint64_t)proczero, PGSIZE, PTE_R | PTE_X | PTE_U);
  vmmap(initproc->upgtbl, 0x2000, (uint64_t)initproc->ustack, PGSIZE,
        PTE_R | PTE_W | PTE_U);
  vmmap(initproc->upgtbl, TRAMPOLINE, (uint64_t)strap, PGSIZE, PTE_R | PTE_X);
  vmmap(initproc->upgtbl, TRAMPOLINE-PGSIZE, (uint64_t)kernel_stacks[0], PGSIZE,
        PTE_R | PTE_W);
}

void switchto(struct proc *p) { 
  currentproc = p;
  p->state = RUNNING;
  SRET(p);
}

void scheduler() { 
  for(int i = 0; i < MAX_PROC; i++) {
    if (proc[i].state == READY || proc[i].state == RUNNING) {
      switchto(&proc[i]);
    }
  }
  panic("No process to schedule");
}

struct proc* myproc(){
  if (currentproc == NULL) {
    panic("currentproc is NULL");
  }
  return currentproc;
}