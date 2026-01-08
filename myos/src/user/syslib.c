#include "user/syslib.h"

int syscall(int n, uint64_t a0, uint64_t a1, uint64_t a2) {
    register uint64_t x0 asm("a0") = a0;
    register uint64_t x1 asm("a1") = a1;
    register uint64_t x2 asm("a2") = a2;
    register uint64_t x7 asm("a7") = n;
    asm volatile("ecall" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x7) : "memory");
    return x0;
}

void exit(int code) {
    syscall(SC_EXIT, code, 0, 0);
    while (1); // Should not return
}

int open(const char *path, int flags) {
    return syscall(SC_OPEN, (uint64_t)path, flags, 0);
}

int close(int fd) {
    return syscall(SC_CLOSE, fd, 0, 0);
}

int read(int fd, void *buf, int len) {
    return syscall(SC_READ, fd, (uint64_t)buf, len);
}

int write(int fd, const void *buf, int len) {
    return syscall(SC_WRITE, fd, (uint64_t)buf, len);
}

int exec(const char *path, char *const argv[]) {
    return syscall(SC_EXEC, (uint64_t)path, (uint64_t)argv, 0);
}

int yield() {
    return syscall(SC_YIELD, 0, 0, 0);
}

int fork() {
    return syscall(SC_FORK, 0, 0, 0);
}

int wait(int pid) {
    return syscall(SC_WAIT, pid, 0, 0);
}

int getpid() {
    return syscall(SC_GETPID, 0, 0, 0);
}
