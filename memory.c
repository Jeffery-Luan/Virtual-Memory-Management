// memory.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"
#include "utils.h"
#include "tlb.h"

// Global data structures
entry_t page_table[PAGE_TABLE_SIZE];  // Page table
int frames[FRAME_COUNT];              // Frame array to track frame-to-page mapping
int count_pages = 0;                  // # of valid entries in the page table
int count_frames = 0;                 // Next frame index to be used (FIFO)


// initialize the page table and frame array
void init_memory() {
    for (int i = 0; i < PAGE_TABLE_SIZE; i++) {
        page_table[i].bit = 0;
        page_table[i].frame = -1;
        page_table[i].page_num = -1;
    }
    for (int i = 0; i < FRAME_COUNT; i++) {
        frames[i] = -1;
    }
}


// run memory simulation from trace input
void run_memory_simulation(FILE *fp, const char *task) {
    char buffer[64];
    int logical_address;
    entry_t TLB[TLB_SIZE] = {0};      // initialize the TLB
    unsigned long time = 0;           // global time counter for LRU

    int use_tlb = (strcmp(task, "task4") == 0);  // use TLB only in task4
    int use_fifo = (strcmp(task, "task3") == 0 || use_tlb);  // use FIFO eviction in task3 and task4

    while (fgets(buffer, sizeof(buffer), fp)) {
        time++;
        logical_address = atoi(buffer);
        int offset = logical_address & OFFSET_MASK;                     // extract offset (lower 12 bits)
        int page_num = (logical_address >> OFFSET_BITS) & PAGE_MASK;   // extract page number (middle 10 bits)

        printf("logical-address=%d,page-number=%d,offset=%d\n", logical_address, page_num, offset);

        if (strcmp(task, "task1") == 0) continue;   // Task1 only prints logical address breakdown

        int tlb_index = -1;

        // TLB lookup (only for task4)
        if (use_tlb) {
            tlb_index = in_tables(page_num, TLB, TLB_SIZE);
            if (tlb_index != -1) {
                // TLB hit
                printf("tlb-hit=1,page-number=%d,frame=%d,physical-address=%d\n",
                       page_num, TLB[tlb_index].frame, offset + (TLB[tlb_index].frame << OFFSET_BITS));
                TLB[tlb_index].time = time;
                continue;
            } else {
                // TLB miss
                printf("tlb-hit=0,page-number=%d,frame=none,physical-address=none\n", page_num);
            }
        }

        // Page table lookup
        int page_index = in_tables(page_num, page_table, count_pages);

        if (page_index != -1) {
            // Page hit (no page fault)
            if (use_tlb) {
                tlb_insert(TLB, page_num, page_table[page_index].frame, time);  // Insert into TLB
            }
            printf("page-number=%d,page-fault=0,frame-number=%d,physical-address=%d\n",
                page_num, page_table[page_index].frame,
                offset + (page_table[page_index].frame << OFFSET_BITS));
        } else {
            // Page fault: check if frame needs to be evicted (FIFO)
            int evicted_page = -1;

            if (use_fifo && frames[count_frames] != -1) {
                // find which page occupies the current frame
                for (int j = 0; j < count_pages; j++) {
                    if (page_table[j].frame == count_frames && page_table[j].bit == 1) {
                        evicted_page = page_table[j].page_num;
                        page_table[j].bit = 0;  // mark as invalid
                        break;
                    }
                }

                // output eviction info and flush TLB if needed
                if (evicted_page != -1) {
                    printf("evicted-page=%d,freed-frame=%d\n", evicted_page, count_frames);
                    if (use_tlb) tlb_flush(TLB, evicted_page);
                }
            }

            // allocate new page into the current frame
            frames[count_frames] = page_num;
            page_table[count_pages] = (entry_t){.bit = 1, .frame = count_frames, .page_num = page_num};
            count_pages++;

            // insert into TLB if applicable
            if (use_tlb) tlb_insert(TLB, page_num, count_frames, time);

            // output page fault resolution
            printf("page-number=%d,page-fault=1,frame-number=%d,physical-address=%d\n",
                   page_num, count_frames, offset + (count_frames << OFFSET_BITS));

            // move to next frame (FIFO style)
            count_frames = (count_frames + 1) % FRAME_COUNT;
        }
    }
}
