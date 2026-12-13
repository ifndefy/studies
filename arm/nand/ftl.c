#include "ftl.h"
#include "nand.h"
#include "uart.h"

#define NUM_LPN     8
#define UNMAPPED    0xFFFFFFFF

unsigned int map[NUM_LPN];
unsigned int next_free;

void ftl_init(void) {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        nand_erase(i);
    }
    for (int i = 0; i < NUM_LPN; i++) {
        map[i] = UNMAPPED;
    }
    next_free = 0;
}

void ftl_write(unsigned int lpn, const unsigned char *data) {
    if (lpn >= NUM_LPN) {
        panic("ERR: ftl_write lpn out of range\n");
    }
    if (next_free >= NUM_BLOCKS * PAGES_PER_BLOCK) {
        panic("ERR: ftl_write: out of free pages\n");
    }
    unsigned int block = next_free / PAGES_PER_BLOCK;
    unsigned int page = next_free % PAGES_PER_BLOCK;
    nand_program(block, page, data);
    map[lpn] = next_free;
    next_free++;
}

void ftl_read(unsigned int lpn, unsigned char *buf) {
    if (lpn >= NUM_LPN) {
        panic("ERR: ftl_read>lpn >= NUM_LPN\n");
    }
    if (map[lpn] == UNMAPPED) {
        for (int i = 0; i < PAGE_SIZE; i++) {
            buf[i] = 0;
        }
    }
    else {
        unsigned int block = map[lpn] / PAGES_PER_BLOCK;
        unsigned int page = map[lpn] % PAGES_PER_BLOCK;
        nand_read(block, page, buf);
    }
}