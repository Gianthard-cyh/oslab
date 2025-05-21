#ifndef __KERNEL_TIMER_H
#define __KERNEL_TIMER_H

#include <stdint.h>
#include "kernel/sbi.h"

// 全局变量声明
extern volatile uint64_t ticks;        // 系统启动后的时钟周期计数
extern volatile uint64_t kernel_time;  // 内核运行时间(以微秒为单位)

// 函数声明
void timerinit(void);                 // 初始化定时器
void timerhandler(void);               // 时钟中断处理函数
uint64_t get_cycles(void);             // 获取当前时间(以时钟周期计)
uint64_t get_time_us(void);            // 获取当前时间(以微秒为单位)
void delay_us(uint64_t us);            // 延时函数(以微秒为单位)
void delay_ms(uint64_t ms);            // 延时函数(以毫秒为单位)

#endif // __KERNEL_TIMER_H
