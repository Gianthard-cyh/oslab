#ifndef INCLUDE_KERNEL_PROC_H_
#define INCLUDE_KERNEL_PROC_H_

#include "stdint.h"

#define MAX_PROC 128

struct trapframe {
  // uint64_t kernel_satp;   // kernel page table
  // uint64_t kernel_sp; // top of process's kernel stack
  // uint64_t kernel_trap;   // usertrap()
  // uint64_t epc; // saved user program counter
  // uint64_t kernel_hartid; // saved kernel tp
  // uint64_t r0;
  uint64_t ra;
  uint64_t sp;
  uint64_t gp;
  uint64_t tp;
  uint64_t t0;
  uint64_t t1;
  uint64_t t2;
  uint64_t s0;
  uint64_t s1;
  uint64_t a0;
  uint64_t a1;
  uint64_t a2;
  uint64_t a3;
  uint64_t a4;
  uint64_t a5;
  uint64_t a6;
  uint64_t a7;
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
  uint64_t t3;
  uint64_t t4;
  uint64_t t5;
  uint64_t t6;
  uint64_t cause;
  uint64_t status;
  uint64_t epc;
};

struct proc {
  int pid;
  struct trapframe *trapframe; // 保存中断前用户态寄存器
  // struct context context;      // 内核上下文（供swtch使用）
};

void procinit();
void scheduler();

#endif // INCLUDE_KERNEL_PROC_H_
