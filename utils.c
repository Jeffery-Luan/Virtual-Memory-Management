// utils.c
#include "memory.h"
#include "utils.h"

// check if a page number exists in a given table (page table or TLB)
// returns the index of the matching entry if found and valid (bit == 1), otherwise -1
int in_tables(int page_num, entry_t table[], int count) {
    for (int i = 0; i < count; i++) {
        if (table[i].page_num == page_num && table[i].bit == 1) {
            return i;  // Match found
        }
    }
    return -1;  // Not found
}
