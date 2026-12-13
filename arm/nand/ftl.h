#ifndef FTL_H
#define FTL_H

void ftl_init(void);
unsigned int alloc_page(void);
void ftl_write(unsigned int lpn, const unsigned char *data);
void ftl_read(unsigned int lpn, unsigned char *buf);

#endif