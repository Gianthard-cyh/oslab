.global _start
.extern main
.section .text._start

_start:
    la      sp, stack_top

    call    main

    .section .bss
    .align  16

stack_top:
    .space  0x1000
