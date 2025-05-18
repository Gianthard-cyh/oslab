#ifndef INCLUDE_COMMON_DEFS_H_
#define INCLUDE_COMMON_DEFS_H_

#define NULL 0
#define EXTRACT_BITS(val, high, low)                                           \
  (((val) >> (low)) & ((1UL << ((high) - (low) + 1)) - 1))

#ifndef __ASSEMBLER__ // 汇编代码中不需要定义
typedef unsigned long size_t;
#endif // !__ASSEMBLER__ // 汇编代码中不需要定义


#endif // INCLUDE_COMMON_DEFS_H_
