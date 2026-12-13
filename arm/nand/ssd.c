#include "nand.h"
#include "uart.h"
#include "ftl.h"

unsigned char arr2[PAGE_SIZE];
char line[64];

void reset(void) {
    ftl_init();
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
            ftl_write(page, arr2);
        }
        else if (line[0] == 'r') {
            ftl_read(page, arr2);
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