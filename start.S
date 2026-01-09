# Bare-metal startup code for RISC-V

.section .text.init
.global _start

_start:
    # Set up stack pointer (end of RAM region)
    li sp, 0x80100000

    # Clear BSS section (if any)
    # For simplicity, we skip this for now

    # Jump to C main function
    call main

    # If main returns, loop forever
1:  j 1b
