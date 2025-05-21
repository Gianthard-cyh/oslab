#include <kernel/sbi.h>

struct sbi_ret_t sbi_set_timer(uint64_t stime_value) {
  return sbi_call(SBI_EID_TIME, SBI_FID_TIME_SET_TIMER, stime_value, 0, 0);
}

struct sbi_ret_t sbi_debug_console_write(unsigned long num_bytes,
                                         unsigned long base_addr_lo,
                                         unsigned long base_addr_hi) {
  return sbi_call(SBI_EID_DBCN, SBI_FID_DBCN_CONSOLE_WRITE, num_bytes,
                  base_addr_lo, base_addr_hi);
}

struct sbi_ret_t sbi_debug_console_read(unsigned long num_bytes,
                                        unsigned long base_addr_lo,
                                        unsigned long base_addr_hi) {
  return sbi_call(SBI_EID_DBCN, SBI_FID_DBCN_CONSOLE_READ, num_bytes,
                  base_addr_lo, base_addr_hi);
}

struct sbi_ret_t sbi_debug_console_write_byte(uint8_t byte) {
  return sbi_call(SBI_EID_DBCN, SBI_FID_DBCN_CONSOLE_WRITE_BYTE, (long)byte, 0,
                  0);
}
