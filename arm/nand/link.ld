/*
Linker script language
*/

MEMORY {
    FLASH (rx)  :   ORIGIN = 0x00000000, LENGTH = 256K
    RAM (wrx)   :   ORIGIN = 0x20000000, LENGTH = 64K
}
SECTIONS {
    .text : {
        KEEP(*(.vectors))
        *(.text*)
        *(.rodata*)
    } > FLASH
    .bss : {
        /* section for globals with no starting value or a starting value of zero */
        *(.bss*)
    } > RAM
}