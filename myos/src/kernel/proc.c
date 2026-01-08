#include "kernel/proc.h"
#include "common/defs.h"
#include "common/string.h"
#include "kernel/apps.h"
#include "kernel/ramfs.h"
#include "kernel/elf.h"
#include "kernel/kalloc.h"
#include "kernel/printf.h"
#include "kernel/syscall.h"
#include "kernel/trap.h"
#include "stdint.h"
#include <stdint.h>

struct proc proc[MAX_PROC];
void *kernel_stacks[MAX_PROC];

struct proc *initproc;
struct proc *currentproc;
static uint8_t userstack[4096];

#define SYSCALL3(n, a0, a1, a2)                                                \
  ({                                                                           \
    register uint64_t x0 asm("a0") = (uint64_t)(a0);                           \
    register uint64_t x1 asm("a1") = (uint64_t)(a1);                           \
    register uint64_t x2 asm("a2") = (uint64_t)(a2);                           \
    register uint64_t x7 asm("a7") = (uint64_t)(n);                            \
    asm volatile("ecall" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x7) : "memory");   \
    x0;                                                                        \
  })

__attribute__((section(".text.proczero"))) void proczero() {
  SYSCALL3(SC_WRITE, 0, (uint64_t)0x2000, 10);
  SYSCALL3(SC_EXEC, (uint64_t)0x2010, 0, 0);
  SYSCALL3(SC_EXIT, 0, 0, 0);
}

struct proc *allocproc() {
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

int exec(const char *name) {
  const ramfs_file_t *file = ramfs_open(name);
  if (!file) {
    printf("exec: app %s not found\n", name);
    return -1;
  }

  printf("Executing app %s: start: %p, size: %ld\n", name, file->start,
         file->size);
  struct proc *p = allocproc();
  if (!p) {
    panic("Failed to allocate process");
    return -1;
  }

  uint64_t app_size = file->size;
  uint64_t app_pages = PGROUNDUP(app_size) / PGSIZE;
  uint64_t app_end = USERBASE + app_size;
  uint64_t app_stack = PGROUNDUP(app_end) + PGSIZE;

  p->state = NEW;
  p->trapframe = (struct trapframe *)KSTACK_BOTTOM(p->pid) - 1;
  struct trapframe *tf = p->trapframe;
  tf->epc = (uint64_t)USERBASE;
  tf->sp = (uint64_t)app_stack + PGSIZE;
  tf->status = 1 << 5;
  tf->kernel_satp = SATP(kpagetable);
  tf->kernel_sp = KSTACK_BOTTOM(0) - sizeof(struct trapframe);
  tf->kernel_traphandler = (uint64_t)trap_handler;

  p->upgtbl = kalloc();
  p->ustack = kalloc();

  p->kcontext.sp = KSTACK_BOTTOM(p->pid) - sizeof(struct trapframe);
  p->kcontext.ra = (uint64_t)retmyproc;

  if (!p->upgtbl) {
    panic("Failed to allocate memory for user proc's page table");
    return -1;
  }
  if (!p->ustack) {
    panic("Failed to allocate memory for user proc's user stack");
    return -1;
  }
  memset(p->upgtbl, 0, PGSIZE);
  memset(p->ustack, 0, PGSIZE);

  load_elf(file->start, p->upgtbl);

  vmmap(p->upgtbl, app_stack, (uint64_t)p->ustack, PGSIZE,
        PTE_R | PTE_W | PTE_U);
  vmmap(p->upgtbl, TRAMPOLINE, (uint64_t)strap, PGSIZE, PTE_R | PTE_X);
  vmmap(p->upgtbl, TRAMPOLINE - PGSIZE, (uint64_t)kernel_stacks[p->pid], PGSIZE,
        PTE_R | PTE_W);

  p->parent = myproc();
  for (int i = 0; i < MAX_CHILD_PROC; i++) {
    if (myproc()->children[i] == NULL) {
      myproc()->children[i] = p;
      break;
    }
  }

  p->state = READY;

  scheduler();

  return p->pid;
}

void procinit() {
  LOG_INFO("Process initializing...");
  printf("\033[32m%d app(s) found:\033[0m\n", app_meta_.num);
  for (int i = 0; i < app_meta_.num; i++) {
    printf("\033[32mApp %d: start: %p, end: %p\033[0m\n", i,
           app_meta_.apps[i].start, app_meta_.apps[i].end);
  }
  mapkstacks();

  initproc = &proc[0];

  struct trapframe *tf = (struct trapframe *)KSTACK_BOTTOM(0) - 1;
  tf->epc = (uint64_t)0x1000;
  tf->sp = (uint64_t)0x2000 + PGSIZE;
  tf->status = 1 << 5;
  tf->kernel_satp = SATP(kpagetable);
  tf->kernel_sp = KSTACK_BOTTOM(0) - sizeof(struct trapframe);
  tf->kernel_traphandler = (uint64_t)trap_handler;

  initproc->pid = 0;
  initproc->state = READY;
  initproc->trapframe = tf;
  initproc->upgtbl = kalloc();
  initproc->ustack = kalloc();

  initproc->kcontext.sp = KSTACK_BOTTOM(0) - sizeof(struct trapframe);
  initproc->kcontext.ra = (uint64_t)retmyproc;

  if (!initproc->upgtbl) {
    panic("Failed to allocate memory for initproc's page table");
    return;
  }
  if (!initproc->ustack) {
    panic("Failed to allocate memory for initproc's user stack");
    return;
  }

  memset(initproc->upgtbl, 0, PGSIZE);
  memset(initproc->ustack, 0, PGSIZE);

  char hellostr[] = "helloproc0";
  char app_name[] = "01_init";
  memcpy((void *)initproc->ustack, hellostr, sizeof(hellostr));
  memcpy((void *)initproc->ustack + 16, app_name, sizeof(app_name));

  vmmap(initproc->upgtbl, 0x1000, (uint64_t)proczero, PGSIZE,
        PTE_R | PTE_X | PTE_U);
  vmmap(initproc->upgtbl, 0x2000, (uint64_t)initproc->ustack, PGSIZE,
        PTE_R | PTE_W | PTE_U);
  vmmap(initproc->upgtbl, TRAMPOLINE, (uint64_t)strap, PGSIZE, PTE_R | PTE_X);
  vmmap(initproc->upgtbl, TRAMPOLINE - PGSIZE, (uint64_t)kernel_stacks[0],
        PGSIZE, PTE_R | PTE_W);

  currentproc = initproc;
}

void retmyproc() {
  struct proc *p = myproc();
  SRET(p);
}

void switchto(struct proc *p) {
  struct proc *oldproc = myproc();
  currentproc = p;
  p->state = RUNNING;
  if (oldproc != currentproc) {
    ctxswitch(&oldproc->kcontext, &p->kcontext);
  }
  retmyproc();
}

void scheduler() {
  static int last_pid = -1; // 记录上次调度的进程ID
  int start_pid;

  // 从上次调度的下一个进程开始查找
  if (last_pid == -1) {
    start_pid = 0; // 第一次调度时从0开始
  } else {
    start_pid = (last_pid + 1) % MAX_PROC; // 下一个进程ID
  }

  int pid = start_pid;
  do {
    if (proc[pid].state == READY || proc[pid].state == RUNNING) {
      last_pid = pid; // 更新last_pid为当前调度的进程
      LOG_DEBUG("Switching to process %d", pid);
      switchto(&proc[pid]);
      return;
    }
    pid = (pid + 1) % MAX_PROC; // 循环查找下一个进程
  } while (pid != start_pid); // 直到搜索了一整圈

  panic("No process to schedule");
}

struct proc *myproc() {
  if (currentproc == NULL) {
    panic("currentproc is NULL");
  }
  return currentproc;
}
// force rebuild
