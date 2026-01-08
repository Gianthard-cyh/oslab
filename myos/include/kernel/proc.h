#ifndef INCLUDE_KERNEL_PROC_H_
#define INCLUDE_KERNEL_PROC_H_

#include "kernel/trap.h"
#include "stdint.h"
#include "kernel/vm.h"

#define MAX_PROC 128
#define MAX_CHILD_PROC 16
#define NUMGUARDPG 1
#define KSTACK_SIZE (PGSIZE)
#define KSTACK_BOTTOM(i) (TRAMPOLINE - (i) * (PGSIZE + NUMGUARDPG * PGSIZE))
#define KSTACK_TOP(i) (KSTACK_BOTTOM(i) - KSTACK_SIZE)
#define USERBASE 0x1000

enum procstate {
  EMPTY,
  NEW,
  READY,
  RUNNING,
  WAITING,
  EXITED,
  PROCSTATE_NUM
};

struct kcontext {
    uint64_t ra;   // return address (x1)
    uint64_t sp;   // stack pointer (x2)
    uint64_t s0;
    uint64_t s1;  
    uint64_t s2;  
    uint64_t s3;
    uint64_t s4;
    uint64_t s5;
    uint64_t s6;
    uint64_t s7;
    uint64_t s8;
    uint64_t s9;
    uint64_t s10;
    uint64_t s11;
};

struct proc {
  int pid;
  enum procstate state;
  struct trapframe *trapframe;            // 保存中断前用户态寄存器
  struct kcontext kcontext;               // 内核上下文
  uint64_t exit_code;                     // 退出代码
  pagetable_t upgtbl;                     // 进程页表
  char *ustack;                           // 用户栈
  struct proc *parent;                    // 父进程
  struct proc *children[MAX_CHILD_PROC];  // 子进程
};

extern struct proc proc[MAX_PROC];

void procinit();
void scheduler();
struct proc* myproc();

int copyout(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t len);
int copyin(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t len);
int copyinstr(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t max);

int exec(const char *name);
void ctxswitch(struct kcontext *oldctx, struct kcontext *newctx);
void retmyproc();

#endif // INCLUDE_KERNEL_PROC_H_
