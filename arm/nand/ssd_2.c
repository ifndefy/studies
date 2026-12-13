#include "nand.h"
#include "uart.h"

const unsigned char arr1[PAGE_SIZE] = "foobar\n";
unsigned char arr2[PAGE_SIZE];
char line[64];

void reset(void) {
    nand_erase(0);
    nand_program(0, 0, arr1);
    // nand_program(0, 0, arr1); // written once rule
    nand_read(0, 0, arr2);
    uart_puts((const char *)arr2);
    while (1) {
        uart_puts("> ");
        uart_gets(line, 64);
        uart_puts(line);
        uart_puts("\n");
    }
}

__attribute__((section(".vectors")))
const void *vectors[2] = {
    (void *)0x20010000,
    reset,
};