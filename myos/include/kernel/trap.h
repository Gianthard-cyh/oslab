#ifndef INCLUDE_KERNEL_TRAP_H_
#define INCLUDE_KERNEL_TRAP_H_

#include "kernel/vm.h"

#define TRAMPOLINE (MAXVA - PGSIZE)
#define TRAPFRAME (TRAMPOLINE - PGSIZE)

#ifndef __ASSEMBLER__ // 汇编代码中不需要定义

#include <stdint.h>
#define SRETADDR (TRAMPOLINE + (uint64_t)sret - (uint64_t)strap)
#define SRET(p) do { \
  ((void (*)(struct trapframe*, void*))(void*)TRAMPOLINE + (uint64_t)sret - (uint64_t)strap)  \
  (p->trapframe, (void *)((8L << 60) | ((uint64_t)p->upgtbl >> 12)));  \
} while (0)

struct trapframe {
  // -------- 通用寄存器部分 --------
  uint64_t ra;         // 0x00
  uint64_t sp;         // 0x08
  uint64_t gp;         // 0x10
  uint64_t tp;         // 0x18
  uint64_t t0;         // 0x20
  uint64_t t1;         // 0x28
  uint64_t t2;         // 0x30
  uint64_t s0;         // 0x38
  uint64_t s1;         // 0x40
  uint64_t a0;         // 0x48
  uint64_t a1;         // 0x50
  uint64_t a2;         // 0x58
  uint64_t a3;         // 0x60
  uint64_t a4;         // 0x68
  uint64_t a5;         // 0x70
  uint64_t a6;         // 0x78
  uint64_t a7;         // 0x80
  uint64_t s2;         // 0x88
  uint64_t s3;         // 0x90
  uint64_t s4;         // 0x98
  uint64_t s5;         // 0xa0
  uint64_t s6;         // 0xa8
  uint64_t s7;         // 0xb0
  uint64_t s8;         // 0xb8
  uint64_t s9;         // 0xc0
  uint64_t s10;        // 0xc8
  uint64_t s11;        // 0xd0
  uint64_t t3;         // 0xd8
  uint64_t t4;         // 0xe0
  uint64_t t5;         // 0xe8
  uint64_t t6;         // 0xf0

  // -------- trap 相关 --------
  uint64_t cause;      // 0xf8
  uint64_t status;     // 0x100
  uint64_t epc;        // 0x108

  // -------- 内核协助信息 --------
  uint64_t kernel_satp; // 0x110
  uint64_t kernel_sp;   // 0x118
  uint64_t kernel_traphandler; // 0x120
};

void sret(struct trapframe *, pagetable_t satp);
void trapinit();
void strap();
void trap_handler();

void intr_on();
void intr_off();
int intr_get();

#endif // __ASSEMBLER__

#endif // INCLUDE_KERNEL_TRAP_H_
