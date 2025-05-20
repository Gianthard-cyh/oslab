#include "kernel/proc.h"
#include "common/defs.h"
#include "kernel/printf.h"
#include "kernel/syscall.h"
#include "kernel/trap.h"
#include "kernel/kalloc.h"
#include "common/string.h"
#include "kernel/apps.h"
#include "kernel/elf.h"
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

__attribute__((section(".text.proczero")))
void proczero() {
  SYSCALL3(SC_WRITE, 0, (uint64_t)0x2000, 10);
  SYSCALL3(SC_EXEC, 0, 0, 0);
  SYSCALL3(SC_EXIT, 0, 0, 0);
}

struct proc* allocproc() {
  for (int i = 0; i < MAX_PROC; i++) {
    if (proc[i].state == EMPTY) {
      proc[i].state = NEW;
      proc[i].pid = i;
      return &proc[i];
    }
  }
  return NULL;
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

void exec(int app_id){
  if (app_id < 0 || app_id >= app_meta_.num) {
    printf("Invalid app ID: %d\n", app_id);
    return;
  }

  app_info_t *app = &app_meta_.apps[app_id];
  printf("Executing app %d: start: %p, end: %p\n", app_id, app->start, app->end);
  struct proc *p = allocproc();
  if (!p) {
    panic("Failed to allocate process");
    return;
  }

  uint64_t app_size = app_meta_.apps[app_id].end - app_meta_.apps[app_id].start;
  uint64_t app_pages = PGROUNDUP(app_size) / PGSIZE;
  uint64_t app_end = USERBASE + app_size;
  uint64_t app_stack = PGROUNDUP(app_end) + PGSIZE;

  p->state = NEW;
  p->trapframe = (struct trapframe *)KSTACK_BOTTOM(p->pid) - 1;
  struct trapframe *tf = p->trapframe;
  tf->epc = (uint64_t)USERBASE;
  tf->sp = (uint64_t)USERBASE + PGSIZE;
  tf->kernel_satp = SATP(kpagetable);
  tf->kernel_sp = KSTACK_BOTTOM(0)-sizeof(struct trapframe);
  tf->kernel_traphandler = (uint64_t)trap_handler;
  
  p->upgtbl = kalloc();
  p->ustack = kalloc();

  p->kcontext.sp = KSTACK_BOTTOM(p->pid) - sizeof(struct trapframe);
  p->kcontext.ra = (uint64_t)retmyproc;

  if(!p->upgtbl) {
    panic("Failed to allocate memory for user proc's page table");
    return;
  }
  if(!p->ustack) {
    panic("Failed to allocate memory for user proc's user stack");
    return;
  }
  memset(p->upgtbl, 0, PGSIZE);
  memset(p->ustack, 0, PGSIZE);

  // for (uint64_t i = 0; i < app_pages; i++) {
  //   uint64_t copy_size;
  //   if (i == app_pages - 1) {
  //     copy_size = app_size - i * PGSIZE;
  //   } else {
  //     copy_size = PGSIZE;
  //   }
    
  //   void* page_mem = kalloc();
  //   if (!page_mem) {
  //     panic("Failed to allocate memory for application code page");
  //     return;
  //   }
    
  //   void* src_addr = (void*)((uint64_t)app_meta_.apps[app_id].start + i * PGSIZE);

  //   memset((char*)page_mem + (PGSIZE - copy_size), 0, PGSIZE);
  //   memcpy(page_mem, src_addr, copy_size);
    
  //   uint64_t va = USERBASE + i * PGSIZE;
  //   vmmap(p->upgtbl, va, (uint64_t)page_mem, PGSIZE, PTE_R | PTE_X | PTE_U);
  // }
  load_elf(app_meta_.apps[app_id].start, p->upgtbl);
  
  vmmap(p->upgtbl, app_stack, (uint64_t)p->ustack, PGSIZE,
        PTE_R | PTE_W | PTE_U);
  vmmap(p->upgtbl, TRAMPOLINE, (uint64_t)strap, PGSIZE, PTE_R | PTE_X);
  vmmap(p->upgtbl, TRAMPOLINE-PGSIZE, (uint64_t)kernel_stacks[p->pid], PGSIZE,
        PTE_R | PTE_W);
  
  p->state = READY;

  scheduler();
  panic("exec: scheduler returned");
}

void procinit() {
  LOG_INFO("Process initializing...");
  printf("\033[32m%d app(s) found:\033[0m\n", app_meta_.num);
  for (int i = 0; i < app_meta_.num; i++) {
    printf("\033[32mApp %d: start: %p, end: %p\033[0m\n", i, app_meta_.apps[i].start,
           app_meta_.apps[i].end);
  }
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

  initproc->kcontext.sp = KSTACK_BOTTOM(0) - sizeof(struct trapframe);
  initproc->kcontext.ra = (uint64_t)retmyproc;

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
  
  currentproc = initproc;
}

void retmyproc(){
  struct proc *p = myproc();
  SRET(p);
}

void switchto(struct proc *p) { 
  struct proc *oldproc = myproc();
  currentproc = p;
  p->state = RUNNING;
  if(oldproc != currentproc) {
    ctxswitch(&oldproc->kcontext, &p->kcontext);
  }
  retmyproc();
}

void scheduler() { 
  for(int i = 0; i < MAX_PROC; i++) {
    if (proc[i].state == READY || proc[i].state == RUNNING) {
      switchto(&proc[i]);
      return;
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