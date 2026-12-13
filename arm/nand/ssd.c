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
        else if (line[0] == 'c') {
            uart_puts("Host writes: ");
            uart_puts_dec(host_write_count);
            uart_puts("\n");
            uart_puts("NAND writes: ");
            uart_puts_dec(nand_write_count);
            uart_puts("\n");
            if (host_write_count > 0) {
                uart_puts("WAF x100: ");
                uart_puts_dec(nand_write_count * 100 / host_write_count);
                uart_puts("\n");
            }
            for (unsigned int i = 0; i < NUM_BLOCKS; i++) {
                uart_puts("Block: ");
                uart_puts_dec(i);
                uart_puts("\n");
                uart_puts("Erases: ");
                uart_puts_dec(erase_count[i]);
                uart_puts("\n");
            }
        }
        else if (line[0] == 'x') {
            unsigned int x = 1;
            for (unsigned int i = 0; i < 500; i++) {
                x = x * 1103515245 + 12345;
                unsigned int lpn = (x >> 16) % 40;
                arr2[0] = 'A' + (i % 26);
                arr2[1] = '\0';
                ftl_write(lpn, arr2);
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