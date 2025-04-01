/* start.S - 启动代码 */

    .global _start      /* 定义程序入口点 */
    .extern main         /* 声明 main 函数 */

    .section .text
_start:
    /* 初始化堆栈指针 */
    la      sp, stack_top  /* 堆栈指针初始化为栈顶地址 */

    /* 跳转到 C 语言的 main 函数 */
    call    main           /* 调用 main 函数 */

    /* 如果 main 返回，这里可以做一些清理工作 */
    li      a7, 93         /* 系统调用号：退出 */
    ecall                   /* 发起系统调用，退出程序 */

    /* 堆栈空间 */
    .section .bss
    .align  16
stack_top:
    .space  0x1000         /* 1KB 堆栈空间 */
