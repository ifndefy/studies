#ifndef UART_H
#define UART_H

void uart_puts(const char *s);
void panic(const char *msg);
char uart_getc(void);
void uart_gets(char *buf, unsigned int size);

#endif
