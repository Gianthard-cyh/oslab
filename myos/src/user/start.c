#include <stdint.h>
#include "user/syslib.h"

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

char hello[] = "Hello, world!\n";

void _start() {
  while(1) {
    SYSCALL3(SC_WRITE, 0, (uint64_t)hello, sizeof(hello));
  }
  SYSCALL3(SC_EXEC, 0, 0, 0);
  SYSCALL3(SC_EXIT, 0, 0, 0);
}