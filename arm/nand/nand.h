#ifndef NAND_H
#define NAND_H

#define PAGE_SIZE        256
#define PAGES_PER_BLOCK  8
#define NUM_BLOCKS       8

void nand_erase(unsigned int block_num);
void nand_program(unsigned int block, unsigned int page, const unsigned char *data);
void nand_read(unsigned int block,unsigned int page, unsigned char *buf);

#endif