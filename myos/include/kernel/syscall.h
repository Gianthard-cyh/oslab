
#ifndef INCLUDE_KERNEL_SYSCALL_H_
#define INCLUDE_KERNEL_SYSCALL_H_

#include "trap.h"
#include <stdint.h>

enum SysCall {
  SC_EXIT,
  SC_OPEN,
  SC_CLOSE,
  SC_READ,
  SC_WRITE,
  SC_EXEC,
  SC_YIELD,
  SC_FORK,
  SC_WAIT,
  SC_GETPID,
  SC_COUNT
};

void syscall_handler(struct trapframe *tf);

#endif // INCLUDE_KERNEL_SYSCALL_H_
