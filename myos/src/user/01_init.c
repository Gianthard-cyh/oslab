#include <stdint.h>
#include <stddef.h>
#include "user/syslib.h"
#define MAX_APPS 2

#define SYSCALL3(n, a0, a1, a2)                          \
({                                                       \
    register uint64_t x0 asm("a0") = (uint64_t)(a0);     \
    register uint64_t x1 asm("a1") = (uint64_t)(a1);     \
    register uint64_t x2 asm("a2") = (uint64_t)(a2);     \
    register uint64_t x7 asm("a7") = (uint64_t)(n);      \
    asm volatile ("ecall"                                \
                  : "+r"(x0)                             \
                  : "r"(x1), "r"(x2), "r"(x7)            \
                  : "memory");                           \
    x0;                                                  \
})

void _start() {
  // start all apps one by one
  const char *apps[] = {
      "02_hello_yield",
      "03_hello_timer",
      NULL
  };

  for (int i = 0; apps[i] != NULL; i++) {
    SYSCALL3(SC_EXEC, (uint64_t)apps[i], 0, 0);
    SYSCALL3(SC_WAIT, -1, 0, 0);
  }

  SYSCALL3(SC_EXIT, 0, 0, 0);
}