#include "kernel/syscall.h"
#include "kernel/printf.h"
#include "kernel/trap.h"

long sys_exit(long code) {
  panic("sys_exit unimplemented");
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
  if (fd == 0) {
    const char *str = (const char *)buf;
    printf("%s", str);
    return 0;
  }
  panic("sys_write invalid fd");
  return -1;
}

long sys_exec(const char *path, char *const argv[]) {
  panic("sys_exec unimplemented");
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
    tf->a0 = sys_exec((const char *)tf->a0, (char *const *)tf->a1);
    break;
  default:
    panic("unknown syscall");
  }
}
