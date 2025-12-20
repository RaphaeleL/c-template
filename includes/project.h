#ifndef PROJECT_H
#define PROJECT_H

#define QOL_STRIP_PREFIX
#include "../libs/build.h"

// NOTE: here are the function declarations and type definitions for the project module 
//       or just general project-wide definitions

static void print_usage(const char *prog_name) {
    printf("Usage: %s <ARGUMENTS> \n", prog_name);
    printf("\n");
    printf(BOLD"Example Project.\n"RESET);
    printf("\n");
    printf("Options:\n");
    printf("  -h, --help       Show this help message\n");
}

#endif // PROJECT_H
