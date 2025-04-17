#ifndef INCLUDE_KERNEL_KALLOC_H_
#define INCLUDE_KERNEL_KALLOC_H_

#define PGSIZE 4096

#define PGROUNDUP(a) (((uint64_t)(a) + PGSIZE - 1) & ~(PGSIZE - 1))

typedef struct freenode_t {
  struct freenode_t *next;
} freenode_t;

void kinit(void *pa_start, void *pa_end);
void *kalloc(void);
void kfree(void *pa);

void test_kalloc_and_kfree();

#endif // INCLUDE_KERNEL_KALLOC_H_
