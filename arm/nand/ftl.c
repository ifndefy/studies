#include "ftl.h"
#include "nand.h"
#include "uart.h"

#define NUM_LPN     40
#define NUM_PPN     (NUM_BLOCKS * PAGES_PER_BLOCK)
#define UNMAPPED    0xFFFFFFFF

unsigned int map[NUM_LPN];
unsigned int p2l[NUM_PPN];
unsigned char block_free[NUM_BLOCKS];
unsigned int active_block;
unsigned int active_page;
unsigned char gc_buf[PAGE_SIZE];
unsigned int host_write_count;

void ftl_init(void) {
    host_write_count = 0;
    nand_init();
    for (int i = 0; i < NUM_BLOCKS; i++) {
        nand_erase(i);
    }
    for (int i = 0; i < NUM_LPN; i++) {
        map[i] = UNMAPPED;
    }
    for (int i = 0; i < NUM_PPN; i++) {
        p2l[i] = UNMAPPED;
    }
    for (int i = 0; i < NUM_BLOCKS; i++) {
        block_free[i] = 1;
    }
    active_block = 0;
    block_free[0] = 0;
    active_page = 0;
}

unsigned int alloc_page(void);
void gc(void) {
    unsigned int victim = 0;
    unsigned int min_valid = PAGES_PER_BLOCK + 1;
    for (unsigned int i = 0; i < NUM_BLOCKS; i++) {
        if (i == active_block || block_free[i] == 1) {
            continue;
        }
        unsigned int valid = 0;
        for (unsigned int j = 0; j < PAGES_PER_BLOCK; j++) {
            if (p2l[i * PAGES_PER_BLOCK + j] != UNMAPPED) {
                valid++;
            }
        }
        if (valid < min_valid || (valid == min_valid && erase_count[i] < erase_count[victim])) {
            min_valid = valid;
            victim = i;
        }
    }
    if (min_valid == PAGES_PER_BLOCK) {
        panic("ERR: gc> no stale pages\n");
    }
    for (unsigned int j = 0; j < PAGES_PER_BLOCK; j++) {
        unsigned int old_ppn = victim * PAGES_PER_BLOCK + j;
        unsigned int lpn = p2l[old_ppn];
        if (lpn == UNMAPPED) {
            continue;
        }
        nand_read(victim, j, gc_buf);
        unsigned int new_ppn = alloc_page();
        nand_program(new_ppn / PAGES_PER_BLOCK, new_ppn % PAGES_PER_BLOCK, gc_buf);
        map[lpn] = new_ppn;
        p2l[new_ppn] = lpn;
        p2l[old_ppn] = UNMAPPED;
    }
    nand_erase(victim);
    block_free[victim] = 1;
}

unsigned int alloc_page(void) {
    if (active_page == PAGES_PER_BLOCK) {
        unsigned int i = NUM_BLOCKS;
        for (unsigned int b = 0; b < NUM_BLOCKS; b++) {
            if (block_free[b] == 1 && (i == NUM_BLOCKS || erase_count[b] < erase_count[i])) {
                i = b;
            }
        }
        if (i == NUM_BLOCKS) {
            panic("ERR: alloc_page> no free blocks\n");
        }
        active_block = i;
        block_free[i] = 0;
        active_page = 0;
        unsigned int free_left = 0;
        for (unsigned int i = 0; i < NUM_BLOCKS; i++) {
            if (block_free[i] == 1) {
                free_left++;
            }
        }
        if (free_left == 0) {
            gc();
        }
    }
    unsigned int ppn = active_block * PAGES_PER_BLOCK + active_page;
    active_page++;
    return ppn;
}

void ftl_write(unsigned int lpn, const unsigned char *data) {
    if (lpn >= NUM_LPN) {
        panic("ERR: ftl_write lpn out of range\n");
    }
    host_write_count++;
    unsigned int ppn = alloc_page();
    unsigned int block = ppn / PAGES_PER_BLOCK;
    unsigned int page = ppn % PAGES_PER_BLOCK;
    if (map[lpn] != UNMAPPED) {
        p2l[map[lpn]] = UNMAPPED;
    }
    nand_program(block, page, data);
    map[lpn] = ppn;
    p2l[ppn] = lpn;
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