// user process entry point
void _start() {
  char s[] = "Process 0 running...";
  syscall3(SC_WRITE, (uint64_t)NULL, (uint64_t)s, sizeof(s));
}