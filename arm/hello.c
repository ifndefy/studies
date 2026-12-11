/*
AI Assisted Learning:
Basic ARM Cortex-M : display "Hello"
*/

#define UART0_DR (*(volatile unsigned int *)0x4000C000)
    // volatile unsigned int *UART0_DR = 0x4000C000

void reset(void) {
    const char *word = "Hello\n";
    for (int i = 0; word[i] != '\0'; i++) {
        UART0_DR = word[i];
    }
    while (1) {
        // infinite loop to prevent returning to a non-existent point of call
        // in real firmware, a new function gets called here to move on to the next step
    }
}

__attribute__((section(".vectors")))
/*
__attribute__ == GCC extension -> gives the compiler extra instructions about the next declaration
section() == tells the compiler to put the next variable into this section with the input name
.vectors == the name to give the section
    default names:
        .text (code)
        .rodata (read only data)
    custom names:
        .vectors (constant data) -> made for this example
*/

const void *vectors[2] = {
    // declares an array of void pointers whose values at the addresses are constant
    (void *)0x20010000,
        // casts the address into a void pointer
        // this value gets loaded into the stack pointer before any code runs
        // the origin of the RAM (provided in link.ld) + the size of the RAM
            // the next address is used as the starting upper boundary
            // the stack grows downward on ARM
    reset,
        // the address of the reset function
        // function identifiers without the () return its address
        // gets loaded into the program counter and the execution begins at that point
};