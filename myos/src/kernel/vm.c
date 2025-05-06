#include "kernel/vm.h"
#include "kernel/kalloc.h"
#include "kernel/printf.h"
#include <stdint.h>
#include <string.h>

pagetable_t kpagetable;

extern char text_begin[];
extern char text_end[];
void strap();

pte_t *walk(pagetable_t pagetable, uint64_t va, int alloc) {
  if (va >= MAXVA)
    panic("walk: va exceeds MAXVA");

  for (int level = SV39_LEVEL - 1; level > 0; level--) {
    pte_t pte = pagetable[PGT_IDX(level, va)];
    if (!(pte & PTE_V)) {
      if (alloc) {
        void *newpt;
        if (!(newpt = kalloc()))
          panic("walk: kalloc() failed");

        memset(newpt, 0, PGSIZE);

        int pte_idx = PGT_IDX(level, va);
        pagetable[pte_idx] = (PPN2PTE(PA2PPN((uint64_t)newpt)) | PTE_V);
        pagetable = (pagetable_t)newpt;
      } else {
        panic("walk: invalid page when not allocating");
      }
    } else {
      pagetable = (pagetable_t)(PTE2PPN(pte) << PGSHIFT);
    }
  }
  return &pagetable[PGT_IDX(0, va)];
}

void kvmmap(pagetable_t kpgtbl, uint64_t va, uint64_t pa, uint64_t sz,
            int perm) {
  int pages = PGROUNDUP(sz) / PGSIZE;
  if ((va % PGSIZE) != 0)
    panic("kvmmap: va not aligned");

  if ((sz % PGSIZE) != 0)
    panic("kvmmap: size not aligned");

  if (sz == 0)
    panic("kvmmap: size ");

  for (int i = 0; i < pages; i++) {
    pte_t *pte = walk(kpagetable, va + i * PGSIZE, 1);
    *pte = *pte | PPN2PTE(PA2PPN(pa + i * PGSIZE)) | perm | PTE_V;
  }
}

void kvminit() {
  LOG_INFO("vm init");

  kpagetable = kalloc();
  if (!kpagetable) {
    panic("kernel pagetable directory alloc failed.");
  }

  memset(kpagetable, 0, PGSIZE);

  kvmmap(kpagetable, (uint64_t)text_begin, (uint64_t)text_begin,
         (uint64_t)text_end - KERNBASE, PTE_R | PTE_X);

  kvmmap(kpagetable, (uint64_t)text_end, (uint64_t)text_end,
         PHYSTOP - (uint64_t)text_end, PTE_R | PTE_W);

  kvmmap(kpagetable, (uint64_t)(MAXVA - PGSIZE), (uint64_t)strap, PGSIZE,
         PTE_R | PTE_X);

  asm volatile("csrw satp, %0"
               :
               : "r"((8L << 60) | ((uint64_t)kpagetable >> 12)));

  asm volatile("sfence.vma");
}
