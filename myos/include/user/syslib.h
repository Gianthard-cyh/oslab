/*
 *  Copyright(c) 2025 0xfe. All Rights Reserved.
 *
 *  Header file for the System Library.
 */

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

// int syscall(const int call_num);
// int puts(const char *str);
