// memory.h
#ifndef MEMORY_H
#define MEMORY_H

#include <stdio.h>

#define PAGE_TABLE_SIZE 1024
#define FRAME_COUNT 256
#define OFFSET_BITS 12
#define PAGE_BITS 10
#define OFFSET_MASK 0xFFF
#define PAGE_MASK 0x3FF
#define TLB_SIZE 32

typedef struct {
    int bit;              // 1 if present
    int frame;            // frame number
    int page_num;         // page number
    unsigned long time;   // for LRU
} entry_t;

void init_memory();
void run_memory_simulation(FILE *fp, const char *task);

#endif