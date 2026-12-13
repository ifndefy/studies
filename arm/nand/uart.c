#include "uart.h"

#define UART0_DR (*(volatile unsigned int *)0x4000C000)
#define UART0_FR (*(volatile unsigned int *)0x4000C018)

void uart_puts(const char *s) {
    for(int i = 0; s[i] != '\0'; i++) {
        UART0_DR = s[i];
    }
}

void uart_puts_dec(unsigned int v) {
    char digits[10];
    int n = 0;
    do {
        digits[n] = '0' + (v % 10);
        v /= 10;
        n++;
    } while (v != 0);
    while (n > 0) {
        n--;
        UART0_DR = digits[n];
    }
}

void panic(const char *msg) {
    uart_puts(msg);
    while (1) {

    }
}

char uart_getc(void) {
    while (UART0_FR & (1 << 4)) {

    }
    return UART0_DR;
}

void uart_gets(char *buf, unsigned int size) {
    if (size == 0) {
        panic("ERR: size is 0\n");
    }
    unsigned int count = 0;
    char c;
    while (1) {
        c = uart_getc();
        if (c == '\r') {
            UART0_DR = '\r';
            UART0_DR = '\n';
            buf[count] = '\0';
            return;
        }
        else if (count < size - 1) {
                UART0_DR = c;
                buf[count] = c;
                count++;
        }
    }
}