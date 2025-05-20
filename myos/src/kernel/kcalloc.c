#include "common/defs.h"
#include "kernel/kalloc.h"
#include "kernel/printf.h"
#include "kernel/vm.h"
#include <common/defs.h>
#include <stdint.h>

static freenode_t *free_head;

static void fill_deadbeef(void *s, size_t n) {
  uint32_t *p = (uint32_t *)s;
  while (n >= sizeof(uint32_t)) {
    *p++ = 0xDEADBEEF;
    n -= sizeof(uint32_t);
  }

  unsigned char *p_byte = (unsigned char *)p;
  while (n--) {
    *p_byte++ = 0xDE;
  }
}

void kinit(void *pa_start, void *pa_end) {
  for (uint64_t p = (uint64_t)pa_start; p + PGSIZE <= (uint64_t)pa_end;
       p += PGSIZE) {
    kfree((void *)p);
  }
}

void *kalloc(void) {
  if (free_head == NULL) {
    return NULL;
  }

  freenode_t *free_page = free_head;
  free_head = free_head->next;

  fill_deadbeef(free_page, PGSIZE);

  LOG_DEBUG("kalloc allocated 0x%lx", free_page);

  return (void *)free_page;
}

void kfree(void *pa) {
  freenode_t *free_page = (freenode_t *)pa;
  free_page->next = free_head;
  free_head = free_page;
}

void test_kalloc_and_kfree() {
  void *pa_start = (void *)0x80240000; // 假设是物理内存的开始地址
  void *pa_end = (void *)0x8024ffff;   // 假设是物理内存的结束地址
  kinit(pa_start, pa_end);             // 初始化内存池

  // 测试分配和释放内存
  void *block1 = kalloc();
  if (block1 != NULL) {
    printf("First allocation succeeded\n");
  } else {
    printf("First allocation failed\n");
  }

  void *block2 = kalloc();
  if (block2 != NULL) {
    printf("Second allocation succeeded\n");
  } else {
    printf("Second allocation failed\n");
  }

  kfree(block1); // 释放内存
  printf("Block1 freed\n");

  void *block3 = kalloc();
  if (block3 != NULL) {
    printf("Third allocation succeeded\n");
  } else {
    printf("Third allocation failed\n");
  }

  // 测试内存填充
  void *block4 = kalloc();
  if (block4 != NULL) {
    printf("Fourth allocation succeeded, checking memory...\n");
    uint32_t *p = (uint32_t *)block4;
    for (int i = 0; i < PGSIZE / sizeof(uint32_t); i++) {
      if (p[i] != 0xDEADBEEF) {
        printf("Memory initialization failed at index %d\n", i);
        break;
      }
    }
    kfree(block4); // 释放测试用的内存
  }
}
