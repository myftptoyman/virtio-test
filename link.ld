OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 64M
}

SECTIONS
{
    . = 0x80000000;

    .htif ALIGN(0x1000) : {
        *(.htif)
    } > RAM

    .text ALIGN(0x1000) : {
        *(.text.init)
        *(.text .text.*)
    } > RAM

    .rodata ALIGN(0x1000) : {
        *(.rodata .rodata.*)
    } > RAM

    .data ALIGN(0x1000) : {
        *(.data .data.*)
        *(.sdata .sdata.*)
    } > RAM

    .bss ALIGN(0x1000) : {
        *(.bss .bss.*)
        *(.sbss .sbss.*)
    } > RAM

    _end = .;
}
