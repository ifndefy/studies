#include "nand.h"

#define UART0_DR (*(volatile unsigned int *)0x4000C000)

const unsigned char arr1[PAGE_SIZE] = "foobar\n";
unsigned char arr2[PAGE_SIZE];

void reset(void) {
    nand_erase(0);
    nand_program(0, 0, arr1);
    nand_read(0, 0, arr2);
    for(int i = 0; arr2[i] != '\0'; i++) { // print until terminator reached
        UART0_DR = arr2[i]; // print to screen
    }
    while (1) {
        // infinite loop to prevent issues when returning to call
    }
}

__attribute__((section(".vectors")))
const void *vectors[2] = {
    (void *)0x20010000,
    reset,
};