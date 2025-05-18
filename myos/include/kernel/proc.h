#ifndef INCLUDE_KERNEL_PROC_H_
#define INCLUDE_KERNEL_PROC_H_

#include "kernel/trap.h"
#include "stdint.h"
#include "kernel/vm.h"

#define MAX_PROC 128
#define NUMGUARDPG 1
#define KSTACK_SIZE (PGSIZE)
#define KSTACK_BOTTOM(i) (TRAMPOLINE - (i) * (PGSIZE + NUMGUARDPG * PGSIZE))
#define KSTACK_TOP(i) (KSTACK_BOTTOM(i) - KSTACK_SIZE)

enum procstate {
  UNUSED,
  READY,
  RUNNING,
  WAITING,
  EXITED,
  PROCSTATE_NUM
};

struct proc {
  int pid;
  enum procstate state;
  struct trapframe *trapframe; // 保存中断前用户态寄存器
  uint64_t exit_code; // 退出代码
  pagetable_t upgtbl; // 进程页表
  char *ustack; // 用户栈
  // struct context context;      // 内核上下文（供swtch使用）
};

void procinit();
void scheduler();
struct proc* myproc();

int copyout(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t len);
int copyin(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t len);
void copyinstr(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t max);

#endif // INCLUDE_KERNEL_PROC_H_
