#ifndef INCLUDE_KERNEL_TRAP_H_
#define INCLUDE_KERNEL_TRAP_H_
#include <kernel/proc.h>

void sret(struct trapframe *);
void trapinit();

#endif // INCLUDE_KERNEL_TRAP_H_
