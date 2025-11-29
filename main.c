// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"
#include "tlb.h"
#include "utils.h"

int main(int argc, char* argv[]) {
    // check argument count 
    if (argc != 5) {
        fprintf(stderr, "Usage: ./translate -f <filename> -t <task>\n");
        return 1;
    }

    char *filename = NULL;
    char *task = NULL;

    // parse command-line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0) {
            filename = argv[i+1];
        } else if (strcmp(argv[i], "-t") == 0) {
            task = argv[i+1];
        }
    }

    // check if arguments are valid 
    if (!filename || !task) {
        fprintf(stderr, "Invalid arguments.\n");
        return 1;
    }

    // open input file 
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Failed to open input file");
        return 1;
    }

    // run memory translation simulation 
    run_memory_simulation(fp, task);

    // close file and exit
    fclose(fp);
    return 0;
}
