.section trampsec
.global strap
.global sret
#define CONTEXT_SIZE 0x128
#include "kernel/trap.h"

strap:
  csrw sscratch, sp
  li sp, TRAMPOLINE
  addi sp, sp, -CONTEXT_SIZE

  sd x1,   0(sp)    # ra
  sd x3,  16(sp)    # gp
  sd x4,  24(sp)    # tp
  sd x5,  32(sp)    # t0
  sd x6,  40(sp)    # t1
  sd x7,  48(sp)    # t2
  sd x8,  56(sp)    # s0/fp
  sd x9,  64(sp)    # s1
  sd x10, 72(sp)    # a0
  sd x11, 80(sp)    # a1
  sd x12, 88(sp)    # a2
  sd x13, 96(sp)    # a3
  sd x14, 104(sp)   # a4
  sd x15, 112(sp)   # a5
  sd x16, 120(sp)   # a6
  sd x17, 128(sp)   # a7
  sd x18, 136(sp)   # s2
  sd x19, 144(sp)   # s3
  sd x20, 152(sp)   # s4
  sd x21, 160(sp)   # s5
  sd x22, 168(sp)   # s6
  sd x23, 176(sp)   # s7
  sd x24, 184(sp)   # s8
  sd x25, 192(sp)   # s9
  sd x26, 200(sp)   # s10
  sd x27, 208(sp)   # s11
  sd x28, 216(sp)   # t3
  sd x29, 224(sp)   # t4
  sd x30, 232(sp)   # t5
  sd x31, 240(sp)   # t6

  csrrw t0, sscratch, 0 # 之前的sp存在sscratch中
  sd t0, 8(sp)    # sp

  csrrw t0, scause, 0
  sd t0, 248(sp)
  csrrw t0, sstatus, 0
  sd t0, 256(sp)
  csrrw t0, sepc, 0
  sd t0, 264(sp)

  ld t0, 272(sp)   # kernel_satp
  ld t1, 280(sp)   # kernel_sp
  ld t2, 288(sp)   # kernel_trap

  mv sp, t1
  csrrw t0, satp, t0
  sfence.vma

  jr t2

sret:
  ld x1,   0(a0)    # ra
  ld x2,   8(a0)    # sp
  ld x3,  16(a0)    # gp
  ld x4,  24(a0)    # tp
  ld x5,  32(a0)    # t0
  ld x6,  40(a0)    # t1
  ld x7,  48(a0)    # t2
  ld x8,  56(a0)    # s0/fp
  ld x9,  64(a0)    # s1
  # a0,a1 之后再恢复
  ld x12, 88(a0)    # a2
  ld x13, 96(a0)    # a3
  ld x14, 104(a0)   # a4
  ld x15, 112(a0)   # a5
  ld x16, 120(a0)   # a6
  ld x17, 128(a0)   # a7
  ld x18, 136(a0)   # s2
  ld x19, 144(a0)   # s3
  ld x20, 152(a0)   # s4
  ld x21, 160(a0)   # s5
  ld x22, 168(a0)   # s6
  ld x23, 176(a0)   # s7
  ld x24, 184(a0)   # s8
  ld x25, 192(a0)   # s9
  ld x26, 200(a0)   # s10
  ld x27, 208(a0)   # s11
  ld x28, 216(a0)   # t3
  ld x29, 224(a0)   # t4
  ld x30, 232(a0)   # t5
  ld x31, 240(a0)   # t6

  ld t2, 248(a0)   # scause
  csrw scause, t2
  ld t2, 256(a0)   # sstatus
  csrw sstatus, t2
  ld t2, 264(a0)   # sepc
  csrw sepc, t2
  mv t3, a1    # a1

  ld a1, 80(a0)    # a1
  ld a0, 72(a0)    # a0

  csrw satp, t3
  sfence.vma

  sret
