// tlb.c
#include <stdio.h>
#include <limits.h>
#include "memory.h"
#include "tlb.h"

// check if the TLB is full (no free entry available)
int tlb_is_full(entry_t TLB[]) {
    for (int i = 0; i < TLB_SIZE; i++) {
        if (TLB[i].bit == 0)
            return 0;  // found a free entry
    }
    return 1;  // all entries are valid
}

// find the index of the least recently used (LRU) entry in TLB
int LRU_find(entry_t TLB[]) {
    unsigned long min_time = INT_MAX;
    int index = -1;
    for (int i = 0; i < TLB_SIZE; i++) {
        if (TLB[i].bit == 1 && TLB[i].time < min_time) {
            min_time = TLB[i].time;
            index = i;
        }
    }
    return index;
}

// insert a page-frame mapping into TLB
void tlb_insert(entry_t TLB[], int page_num, int frame, unsigned long time) {
    int index = 0;

    // ff TLB is full, replace the least recently used entry
    if (tlb_is_full(TLB)) {
        index = LRU_find(TLB);
        printf("tlb-remove=%d,tlb-add=%d\n", TLB[index].page_num, page_num);
    } else {
        // otherwise find the first empty spot
        for (int i = 0; i < TLB_SIZE; i++) {
            if (TLB[i].bit == 0) {
                index = i;
                printf("tlb-remove=none,tlb-add=%d\n", page_num);
                break;
            }
        }
    }

    // insert the new mapping
    TLB[index] = (entry_t){
        .bit = 1,
        .frame = frame,
        .page_num = page_num,
        .time = time
    };
}

// invalidate a TLB entry that maps to a given page
void tlb_flush(entry_t TLB[], int page_num) {
    for (int i = 0; i < TLB_SIZE; i++) {
        if (TLB[i].bit == 1 && TLB[i].page_num == page_num) {
            TLB[i].bit = 0;
            printf("tlb-flush=%d,tlb-size=%d\n", page_num, TLB_SIZE - 1);
            break;
        }
    }
}
