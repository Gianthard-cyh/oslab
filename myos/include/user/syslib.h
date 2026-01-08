/*
 *  Copyright(c) 2025 0xfe. All Rights Reserved.
 *
 *  Header file for the System Library.
 */

#ifndef USER_SYSLIB_H
#define USER_SYSLIB_H

#include <stdint.h>

/*
 *   Definitions
 */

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

int syscall(int n, uint64_t a0, uint64_t a1, uint64_t a2);

void exit(int code);
int open(const char *path, int flags);
int close(int fd);
int read(int fd, void *buf, int len);
int write(int fd, const void *buf, int len);
int exec(const char *path, char *const argv[]);
int yield();
int fork();
int wait(int pid);
int getpid();

#endif // USER_SYSLIB_H
