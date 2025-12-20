#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "../libs/build.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../includes/project.h"

int main(int argc, char *argv[]) {
    init_logger(QOL_LOG_DIAG, true, true);

    mkdir_if_not_exists("logs");
    init_logger_logfile("logs/project_%s.log", DATE);

    const char *prog_name = shift(argc, argv);

    // Check for help flag first
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(prog_name);
            return EXIT_SUCCESS;
        }
    }

    // NOTE: here goes the main functionality of the project

    while (argc > 0) {
        const char *arg = shift(argc, argv);
        info("Processing argument: %s\n", arg);
    }

    return EXIT_SUCCESS;
}
