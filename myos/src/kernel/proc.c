#include "kernel/proc.h"
#include "kernel/printf.h"
#include "kernel/trap.h"
#include "stdint.h"
#include <stdint.h>

struct proc proc[MAX_PROC];
static struct proc initproc;
static struct trapframe initframe;
static uint8_t userstack[4096];

void proczero() { LOG_INFO("Process 0 running..."); }

void procinit() {
  LOG_INFO("Process init");
  initframe.epc = (uint64_t)proczero;
  initframe.sp = (uint64_t)userstack;
  initproc.pid = 0;
  initproc.trapframe = &initframe;
}

void switchto(struct proc *p) { sret(p->trapframe); }

void scheduler() { switchto(&initproc); }
