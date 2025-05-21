/*
 *  Copyright(c) 2025 0xfe. All Rights Reserved.
 *
 *  Header file for OpenSBI.
 */

#ifndef INCLUDE_INCLUDE_SBI_H_
#define INCLUDE_INCLUDE_SBI_H_

#include <stdint.h>

/*
 *  Type definitions
 */

typedef long sbi_error_t;
typedef long sbi_retval_t;
struct sbi_ret_t {
  sbi_error_t error;
  sbi_retval_t value;
};

/*
 *  Return value definitions
 */
#define SBI_SUCCESS ((sbi_error_t)0)
#define SBI_ERR_FAILED ((sbi_error_t) - 1)
#define SBI_ERR_NOT_SUPPORTED ((sbi_error_t) - 2)
#define SBI_ERR_INVALID_PARAM ((sbi_error_t) - 3)
#define SBI_ERR_DENIED ((sbi_error_t) - 4)
#define SBI_ERR_INVALID_ADDRESS ((sbi_error_t) - 5)
#define SBI_ERR_ALREADY_AVAILABLE ((sbi_error_t) - 6)
#define SBI_ERR_ALREADY_STARTED ((sbi_error_t) - 7)
#define SBI_ERR_ALREADY_STOPPED ((sbi_error_t) - 8)
#define SBI_ERR_NO_SHMEM ((sbi_error_t) - 9)

/*
 *  Extension ID definitions
 */
typedef uint32_t sbi_eid_t;
#define SBI_EID_TIME 0x54494D45 // Timer Extension
#define SBI_EID_DBCN 0x4442434E // Debug Console Extension

/*
 *  Function ID definitions
 */
typedef uint32_t sbi_fid_t;
#define SBI_FID_TIME_SET_TIMER 0

#define SBI_FID_DBCN_CONSOLE_WRITE 0
#define SBI_FID_DBCN_CONSOLE_READ 1
#define SBI_FID_DBCN_CONSOLE_WRITE_BYTE 2

static inline struct sbi_ret_t sbi_call(int eid, int fid, uint64_t arg0,
                                        uint64_t arg1, uint64_t arg2) {
  register uint64_t a0 __asm__("a0") = (uint64_t)arg0;
  register uint64_t a1 __asm__("a1") = (uint64_t)arg1;
  register uint64_t a2 __asm__("a2") = (uint64_t)arg2;
  register uint64_t a6 __asm__("a6") = (uint64_t)fid;
  register uint64_t a7 __asm__("a7") = (uint64_t)eid;

  __asm__ volatile("ecall"
                   : "+r"(a0)
                   : "r"(a1), "r"(a2), "r"(a6), "r"(a7)
                   : "memory");

  return (struct sbi_ret_t){.error = a0, .value = a0};
}

struct sbi_ret_t sbi_set_timer(uint64_t stime_value);

struct sbi_ret_t sbi_debug_console_write(unsigned long num_bytes,
                                         unsigned long base_addr_lo,
                                         unsigned long base_addr_hi);

struct sbi_ret_t sbi_debug_console_read(unsigned long num_bytes,
                                        unsigned long base_addr_lo,
                                        unsigned long base_addr_hi);

struct sbi_ret_t sbi_debug_console_write_byte(uint8_t byte);

#endif // INCLUDE_INCLUDE_SBI_H_
