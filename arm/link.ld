/*
Linker script language
*/

MEMORY {
        /* a command that lists the memory regions */
    FLASH (rx)  :   ORIGIN = 0x00000000, LENGTH = 256K
        /* a memory region named FLASH that can read and execute */
        /* Has a starting point of address 0x00000000 and expands up to 0x0003FFFF */
        /* Addresses use 0-F */
    RAM (wrx)   :   ORIGIN = 0x20000000, LENGTH = 64K
        /* a memory region named RAM that can write, read, and execute */
        /* Has a starting point of address 0x20000000 and expands up to 0x2000FFFF */
}
SECTIONS {
        /* a command that places data into memory regions */
    .text : {
        /* a section named '.text' in the elf file*/
        /* the following is the order the data is to be stored in */
        KEEP(*(.vectors))
            /* KEEP() == always retain the data that are classfied as .vectors */
            /* *(.vectors) == .vectors from all files */
        *(.text*)
            /* *(.text) == .text from all files */
        *(.rodata*)
            /* *(.rodata) == .rodata (read only) from all files */
    } > FLASH
        /* puts all the enclosed into the addresses of FLASH */
}