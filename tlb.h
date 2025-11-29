// tlb.h
#ifndef TLB_H
#define TLB_H

#include "memory.h"

int tlb_is_full(entry_t TLB[]);
int LRU_find(entry_t TLB[]);
void tlb_insert(entry_t TLB[], int page_num, int frame, unsigned long time);
void tlb_flush(entry_t TLB[], int page_num);

#endif