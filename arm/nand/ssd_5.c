#include "ftl.h"
#include "nand.h"
#include "uart.h"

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
        else if (line[0] == 's') {
            for (unsigned int i = 0; i < 100; i++) {
                arr2[0] = 'A' + (i % 26);
                arr2[1] = '\0';
                ftl_write(i % 8, arr2);
            }
            uart_puts("Done\n");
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