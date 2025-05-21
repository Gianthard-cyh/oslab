#include "kernel/timer.h"
#include "kernel/printf.h"
#include "kernel/proc.h"
#include "common/defs.h"
#include "kernel/trap.h"

// 时钟相关常量
#define TICKS_PER_SECOND 100                // 每秒时钟周期数
#define USEC_PER_SECOND  1000000            // 每秒微秒数
#define CPU_FREQ         10000000           // 假设CPU频率为10MHz
#define USEC_PER_TICK    (USEC_PER_SECOND / TICKS_PER_SECOND)
#define CYCLES_PER_TICK  (CPU_FREQ / TICKS_PER_SECOND)

// 全局变量
volatile uint64_t ticks = 0;                // 系统启动后的时钟周期计数
volatile uint64_t kernel_time = 0;          // 内核运行时间(以微秒为单位)

// 获取当前时间(以时钟周期计)
uint64_t get_cycles(void) {
    uint64_t time;
    asm volatile("rdtime %0" : "=r"(time));
    return time;
}

// 获取当前时间(以微秒为单位)
uint64_t get_time_us(void) {
    return get_cycles() * USEC_PER_SECOND / CPU_FREQ;
}

// 设置下一次时钟中断
void set_next_timeout(void) {
    uint64_t timebase = get_cycles();
    uint64_t next_tick = timebase + CYCLES_PER_TICK;
    // 使用SBI调用设置下一次定时器中断
    // sbi_set_timer接受的参数是绝对时间值
    LOG_DEBUG("Setting next timer interrupt at %lu cycles.", next_tick);
    struct sbi_ret_t ret = sbi_set_timer(next_tick);
    if (ret.error != SBI_SUCCESS) {
        LOG_ERROR("Failed to set timer, error code: %ld", ret.error);
    }
}

// 禁用定时器中断
void disable_timer(void) {
    // 通过设置定时器为最大值来禁用定时器中断
    struct sbi_ret_t ret = sbi_set_timer((uint64_t)-1);
    if (ret.error != SBI_SUCCESS) {
        LOG_ERROR("Failed to disable timer, error code: %ld", ret.error);
    }
    // 或者可以通过清除sie.STIE位来屏蔽定时器中断
}

// 时钟中断处理函数
void timerhandler(void) {
    LOG_DEBUG("Timer interrupt handler called.");
    // 增加时钟周期计数
    ticks++;
    // 更新内核时间
    kernel_time = ticks * USEC_PER_TICK;
    
    // 设置下一次时钟中断
    set_next_timeout();

    // 每10次时钟中断(约100ms)执行一次进程调度
    if (ticks % 10 == 0) {
      scheduler();
    }
}

// 初始化定时器
void timerinit(void) {
    LOG_INFO("Initializing timer interrupt...");
    
    // 清空计数器
    ticks = 0;
    kernel_time = 0;
    
    // 设置首次时钟中断
    set_next_timeout();

    // 打开定时器中断
    asm volatile("csrs sie, %0" :: "r"(1 << 5));

    
    LOG_INFO("Timer interrupt initialized.");
}

// 延时函数(以微秒为单位)
void delay_us(uint64_t us) {
    uint64_t start = get_time_us();
    while (get_time_us() - start < us) {
        // 空循环等待
    }
}

// 延时函数(以毫秒为单位)
void delay_ms(uint64_t ms) {
    delay_us(ms * 1000);
}
