#include "kernel/syscall.h"
#include "kernel/printf.h"
#include "kernel/trap.h"
#include "kernel/proc.h"
#include "kernel/vm.h"
#include "kernel/apps.h"
#include "common/defs.h"

long sys_exit(long code) {
  struct proc *p = myproc();

  p->exit_code = code;
  p->state = EXITED;
  LOG_INFO("Process %d exited with code %ld", p->pid, code);

  struct proc *parent = p->parent;
  if (parent != NULL && parent->state == WAITING) {
    parent->state = READY;
  }

  scheduler();
  panic("sys_exit: scheduler returned");
  return -1;
}

long sys_open(const char *path, int flags) {
  panic("sys_open unimplemented");
  return -1;
}

long sys_close(int fd) {
  panic("sys_close unimplemented");
  return -1;
}

long sys_read(int fd, void *buf, long len) {
  panic("sys_read unimplemented");
  return -1;
}

long sys_write(int fd, const void *buf, long len) {
  if (len < 0 || len > 128) {
    return -1;
  }

  char kbuf[len];
  copyin(myproc()->upgtbl, kbuf, (uint64_t)buf, len);

  if (fd == 0) {
    printf("%s", kbuf);
    return 0;
  }
  panic("sys_write invalid fd");
  return -1;
}

// long sys_exec(const char *path, char *const argv[]) {
//   panic("sys_exec unimplemented");
//   return -1;
// }

// sys_exec implementation for applist
long sys_exec(const char *path, char *const argv[]) {
  char kpath[128];
  if (copyinstr(myproc()->upgtbl, kpath, (uint64_t)path, 128) < 0) {
    return -1;
  }
  printf(COLOR_YELLOW "[sctrace][pid:%d][sys_exec] path = %s\n" COLOR_RESET,
         myproc()->pid, kpath);
  int new_pid = exec(kpath);
  return new_pid;
}

long sys_yield() {
  myproc()->state = READY;
  scheduler();
  return 0;
}

long sys_fork() {
  panic("sys_fork unimplemented");
  return -1;
}

long sys_wait(int target_pid) {
  struct proc *p = myproc();
  if (target_pid == -1) {
    while (1) {
      for (int i = 0; i < MAX_CHILD_PROC; i++) {
        if (proc[i].parent == p && proc[i].state == EXITED) {
          return proc[i].exit_code;
        }
      }
      p->state = WAITING;
      scheduler();
    }
  } else {
    struct proc *child = &proc[target_pid];

    if (child->state == EMPTY || child->state == NEW) {
      return -1; // No such process
    } else if (child->parent != p) {
      return -2; // Not a child process
    }

    while (child->state != EXITED) {
      p->state = WAITING;
      scheduler();
    }

    child->state = EMPTY;
    child->parent = NULL;

    return child->exit_code;
  }
  return -1;
}

long sys_getpid() {
  return myproc()->pid;
}

void syscall_handler(struct trapframe *tf) {
  switch (tf->a7) {
  case SC_EXIT:
    tf->a0 = sys_exit(tf->a0);
    break;
  case SC_OPEN:
    tf->a0 = sys_open((const char *)tf->a0, (int)tf->a1);
    break;
  case SC_CLOSE:
    tf->a0 = sys_close((int)tf->a0);
    break;
  case SC_READ:
    tf->a0 = sys_read((int)tf->a0, (void *)tf->a1, tf->a2);
    break;
  case SC_WRITE:
    tf->a0 = sys_write((int)tf->a0, (const void *)tf->a1, tf->a2);
    break;
  case SC_EXEC:
    tf->a0 = sys_exec((const char *)tf->a0, (char *const *)tf->a1);
    // tf->a0 = sys_exec((int)tf->a0, (char *const *)tf->a1);
    break;
  case SC_YIELD:
    tf->a0 = sys_yield();
    break;
  case SC_FORK:
    tf->a0 = sys_fork();
    break;
  case SC_WAIT:
    tf->a0 = sys_wait((int)tf->a0);
    break;
  case SC_GETPID:
    tf->a0 = sys_getpid();
    break;
  default:
    panic("unknown syscall");
  }
}
