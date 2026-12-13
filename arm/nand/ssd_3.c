#include "nand.h"
#include "uart.h"

unsigned char arr2[PAGE_SIZE];
char line[64];

void reset(void) {
    nand_erase(0);
    while (1) {
        uart_puts("> ");
        uart_gets(line, 64);
        unsigned int page = line[2] - '0';
        if (line[0] == 'w') {
            int i = 0;
            while (line[i + 4] != '\0') {
                arr2[i] = line[i + 4];
                i++;
            }
            arr2[i] = '\0';
            nand_program(0, page, arr2);
        }
        else if (line[0] == 'r') {
            nand_read(0, page, arr2);
            uart_puts((const char *)arr2);
            uart_puts("\n");
        }
        else {
            uart_puts("ERR: unknown command\n");
        }
    }
}

__attribute__((section(".vectors")))
const void *vectors[2] = {
    (void *)0x20010000,
    reset,
};