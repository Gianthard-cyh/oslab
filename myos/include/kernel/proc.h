#ifndef INCLUDE_KERNEL_PROC_H_
#define INCLUDE_KERNEL_PROC_H_

#include "kernel/trap.h"
#include "stdint.h"

#define MAX_PROC 128

struct proc {
  int pid;
  struct trapframe *trapframe; // 保存中断前用户态寄存器
  // struct context context;      // 内核上下文（供swtch使用）
};

void procinit();
void scheduler();

#endif // INCLUDE_KERNEL_PROC_H_
