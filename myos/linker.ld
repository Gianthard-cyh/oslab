ENTRY(_start)  /* 定义程序的入口点为 _start */

SECTIONS {
  /* 程序加载到 0x80200000 地址 */
  . = 0x80200000; /* 设置程序的起始地址 */

  /* .text 段: 代码段 */
  .text : {
    PROVIDE(text_begin = .);
    _start = .;
    *(.text)   /* 将所有的 .text 节链接到这个段 */
    . = ALIGN(0x1000);
    *(.text.proczero)
    . = ALIGN(0x1000);
    _trampoline = .;
    *(trampsec)
    . = ALIGN(0x1000);
    PROVIDE(text_end = .);
    ASSERT(. - _trampoline == 0x1000, "error: trampoline larger than one page");
    ASSERT(text_end % 0x1000 == 0, "error: text_end not page-aligned!");
  }

  .rodata : {
    . = ALIGN(16);
    *(.srodata .srodata.*)
    . = ALIGN(16);
    *(.rodata .rodata.*)
  }

  .data : {
    *(.data)
  }

  .bss : {
    *(.bss)
  }

  .stack : {
    stack_start = .;
    . += 0x4000;
  }

  .heap : {
    heap_start = .;
    . += 0x10000;
  }

  PROVIDE(end = .);
}
