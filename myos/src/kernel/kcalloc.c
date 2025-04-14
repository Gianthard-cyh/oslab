
#include "common/defs.h"
#include "kernel/kalloc.h"
#include <stddef.h>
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

  return (void *)free_page;
}

void kfree(void *pa) {
  freenode_t *free_page = (freenode_t *)pa;
  free_page->next = free_head;
  free_head = free_page;
}
