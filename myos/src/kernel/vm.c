#include "kernel/vm.h"
#include "kernel/kalloc.h"
#include "kernel/printf.h"
#include "kernel/trap.h"
#include <stdint.h>
#include <string.h>

pagetable_t kpagetable;

extern char text_begin[];
extern char text_end[];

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

void vmmap(pagetable_t pgtbl, uint64_t va, uint64_t pa, uint64_t sz, int perm) {
  LOG_INFO("vmmap: va=0x%lx pa=0x%lx sz=0x%lx perm=0x%x", va, pa, sz, perm);

  int pages = PGROUNDUP(sz) / PGSIZE;
  if ((va % PGSIZE) != 0)
    panic("kvmmap: va not aligned");

  if ((sz % PGSIZE) != 0)
    panic("kvmmap: size not aligned");

  if (sz == 0)
    panic("kvmmap: size ");

  for (int i = 0; i < pages; i++) {
    pte_t *pte = walk(pgtbl, va + i * PGSIZE, 1);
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

  vmmap(kpagetable, (uint64_t)text_begin, (uint64_t)text_begin,
        (uint64_t)text_end - KERNBASE, PTE_R | PTE_X);

  vmmap(kpagetable, (uint64_t)text_end, (uint64_t)text_end,
        PHYSTOP - (uint64_t)text_end, PTE_R | PTE_W);

  vmmap(kpagetable, (uint64_t)(MAXVA - PGSIZE), (uint64_t)strap, PGSIZE,
         PTE_R | PTE_X);

  asm volatile("csrw satp, %0"
               :
               : "r"((8L << 60) | ((uint64_t)kpagetable >> 12)));

  asm volatile("sfence.vma");
}

uint64_t uva2pa(pagetable_t pagetable, uint64_t va) {
  pte_t *pte;
  uint64_t pa;

  if (va >= MAXVA)
    return 0;

  pte = walk(pagetable, va, 0);
  if (pte == 0)
    return 0;
  if ((*pte & PTE_V) == 0)
    return 0;
  if ((*pte & PTE_U) == 0)
    return 0;
  pa = PTE2PA(*pte);
  return pa;
}

int copyout(pagetable_t pagetable, uint64_t dstva, char *src, uint64_t len) {
  uint64_t n, va0, pa0;
  pte_t *pte;

  while (len > 0) {
    va0 = PGROUNDDOWN(dstva);
    if (va0 >= MAXVA)
      return -1;
    pte = walk(pagetable, va0, 0);
    if (pte == 0 || (*pte & PTE_V) == 0 || (*pte & PTE_U) == 0 ||
        (*pte & PTE_W) == 0)
      return -1;
    pa0 = PTE2PA(*pte);
    n = PGSIZE - (dstva - va0);
    if (n > len)
      n = len;
    memcpy((void *)(pa0 + (dstva - va0)), src, n);

    len -= n;
    src += n;
    dstva = va0 + PGSIZE;
  }
  return 0;
}

int copyin(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t len) {
  uint64_t n, va0, pa0;

  while (len > 0) {
    va0 = PGROUNDDOWN(srcva);
    pa0 = uva2pa(pagetable, va0);
    if (pa0 == 0)
      return -1;
    n = PGSIZE - (srcva - va0);
    if (n > len)
      n = len;
    memcpy(dst, (void *)(pa0 + (srcva - va0)), n);

    len -= n;
    dst += n;
    srcva = va0 + PGSIZE;
  }
  return 0;
}

int copyinstr(pagetable_t pagetable, char *dst, uint64_t srcva, uint64_t max) {
  uint64_t n, va0, pa0;
  int got_null = 0;

  while (got_null == 0 && max > 0) {
    va0 = PGROUNDDOWN(srcva);
    pa0 = uva2pa(pagetable, va0);
    if (pa0 == 0)
      return -1;
    n = PGSIZE - (srcva - va0);
    if (n > max)
      n = max;

    char *p = (char *)(pa0 + (srcva - va0));
    while (n > 0) {
      if (*p == '\0') {
        *dst = '\0';
        got_null = 1;
        break;
      } else {
        *dst = *p;
      }
      --n;
      --max;
      p++;
      dst++;
    }

    srcva = va0 + PGSIZE;
  }
  if (got_null) {
    return 0;
  } else {
    return -1;
  }
}
