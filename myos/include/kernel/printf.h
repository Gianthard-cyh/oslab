#ifndef INCLUDE_KERNEL_PRINTF_H_
#define INCLUDE_KERNEL_PRINTF_H_

void printf(const char *fmt, ...);
void panic(const char *s);

#define LOG(level, fmt, ...)                                                   \
  printf("[%s] %s:%d %s() - " fmt "\n", level, __FILE__, __LINE__, __func__,   \
         ##__VA_ARGS__)

#ifdef DEBUG_PRINT
  #define LOG_DEBUG(fmt, ...) LOG("DEBUG", fmt, ##__VA_ARGS__)
#else
  #define LOG_DEBUG(fmt, ...)
#endif

#define LOG_INFO(fmt, ...) LOG("INFO", fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...) LOG("WARN", fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) LOG("ERROR", fmt, ##__VA_ARGS__)

#define COLOR_RED "\033[1;31m"
#define COLOR_GREEN "\033[1;32m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_RESET "\033[0m"

#endif // INCLUDE_KERNEL_PRINTF_H_
