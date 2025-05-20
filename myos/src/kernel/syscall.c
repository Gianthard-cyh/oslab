#include "kernel/syscall.h"
#include "kernel/printf.h"
#include "kernel/trap.h"
#include "kernel/proc.h"
#include "kernel/vm.h"
#include "kernel/apps.h"
#include "common/defs.h"

long sys_exit(long code) {
  myproc()->exit_code = code;
  myproc()->state = EXITED;
  LOG_INFO("Process %d exited with code %ld", myproc()->pid, code);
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
long sys_exec(const int app_id, char *const argv[]) {
  printf(COLOR_YELLOW "[sctrace][pid:%d][sys_exec] app_id = %d\n" COLOR_RESET, myproc()->pid, app_id);
  exec(app_id);
  return -1;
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
    // tf->a0 = sys_exec((const char *)tf->a0, (char *const *)tf->a1);
    tf->a0 = sys_exec((int)tf->a0, (char *const *)tf->a1);
    break;
  default:
    panic("unknown syscall");
  }
}
