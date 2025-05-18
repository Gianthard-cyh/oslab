#ifndef INCLUDE_KERNEL_VM_H_
#define INCLUDE_KERNEL_VM_H_

#include "common/defs.h"

#define PGSIZE 4096
#define PGSHIFT 12

#define PGROUNDUP(sz) (((sz) + PGSIZE - 1) & ~(PGSIZE - 1))
#define PGROUNDDOWN(a) (((a)) & ~(PGSIZE - 1))

#define PTE_V (1L << 0)
#define PTE_R (1L << 1)
#define PTE_W (1L << 2)
#define PTE_X (1L << 3)
#define PTE_U (1L << 4)

#define KERNBASE 0x80200000L
#define PHYSTOP 0x88000000L
#define MAXVA (1L << 38)

#define PTE2PPN(pte) (EXTRACT_BITS(pte, 53, 10))
#define PA2PPN(pa) ((pa) >> PGSHIFT)
#define PPN2PA(ppn) ((ppn) << PGSHIFT)
#define PTE2PA(x) (PPN2PA(PTE2PPN(x)))
#define PPN2PTE(ppn) ((ppn) << 10)
#define PGT_IDX(level, va) EXTRACT_BITS(va, level * 9 + 20, level * 9 + 12)

#define SATP(a) ((8L << 60) | ((uint64_t)(a) >> 12))

#define SV39_LEVEL 3


#ifndef __ASSEMBLER__ // 汇编代码中不需要定义
#include <stdint.h>

typedef uint64_t pte_t;
typedef uint64_t *pagetable_t;
extern pagetable_t kpagetable;

void kvminit();
void vmmap(pagetable_t kpgtbl, uint64_t va, uint64_t pa, uint64_t sz,
            int perm);

#endif // __ASSEMBLER__

#endif // INCLUDE_KERNEL_VM_H_
