#include "nand.h"
#include "uart.h"

unsigned char nand[NUM_BLOCKS][PAGES_PER_BLOCK][PAGE_SIZE];
char page_written[NUM_BLOCKS][PAGES_PER_BLOCK];
unsigned int nand_write_count;
unsigned int erase_count[NUM_BLOCKS];

void nand_init(void) {
    nand_write_count = 0;
    for (int i = 0; i < NUM_BLOCKS; i++) {
        erase_count[i] = 0;
    }
}

void nand_erase(unsigned int block_num) {
    if (block_num >= NUM_BLOCKS) {
        panic("ERR: arg block_num larger than availble blocks\n");
    }
    for (int i = 0; i < PAGES_PER_BLOCK; i++) {
        for (int j = 0; j < PAGE_SIZE; j++) {
            nand[block_num][i][j] = 0xFF;
        }
        page_written[block_num][i] = 0;
    }
    erase_count[block_num]++;
}

void nand_program(unsigned int block, unsigned int page, const unsigned char *data) {
    if (block >= NUM_BLOCKS) {
        panic("ERR: arg block_num larger than availble blocks\n");
    }
    if (page >= PAGES_PER_BLOCK) {
        panic("ERR: arg page larger then available pages\n");
    }
    if (page_written[block][page]) {
        panic("ERR: page is already written\n");
    }
    for (int i = 0; i < PAGE_SIZE; i++) {
        nand[block][page][i] = data[i];
    }
    page_written[block][page] = 1;
    nand_write_count++;
}

void nand_read(unsigned int block,unsigned int page, unsigned char *buf) {
    if (block >= NUM_BLOCKS) {
        panic("ERR: arg block_num larger than availble blocks\n");
    }
    if (page >= PAGES_PER_BLOCK) {
        panic("ERR: arg page larger then available pages\n");
    }
    for (int i = 0; i < PAGE_SIZE; i++) {
        buf[i] = nand[block][page][i];
    }
}