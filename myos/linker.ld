ENTRY(_start)  /* 定义程序的入口点为 _start */

SECTIONS {
  /* 程序加载到 0x80200000 地址 */
  . = 0x80200000; /* 设置程序的起始地址 */

  /* .text 段: 代码段 */
  .text : {
    *(.text)   /* 将所有的 .text 节链接到这个段 */
  }

  .rodata : {
    . = ALIGN(16);
    *(.srodata .srodata.*)
    . = ALIGN(16);
    *(.rodata .rodata.*)
  }

  /* .data 段: 数据段 */
  .data : {
    *(.data)   /* 将所有的 .data 节链接到这个段 */
  }

  /* .bss 段: 未初始化的数据段 */
  .bss : {
    *(.bss)    /* 将所有的 .bss 节链接到这个段 */
  }

  /* 堆栈和堆的定义 */
  .stack : {
    stack_start = .;    /* 堆栈的起始位置 */
    . += 0x4000;        /* 堆栈大小为 16KB */
  }

  /* 堆的位置 */
  .heap : {
    heap_start = .;
    . += 0x10000;       /* 堆大小为 64KB */
  }

  /* 定义入口点 */
  _start = .;
}
