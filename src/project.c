#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "../libs/build.h"

#include "../includes/constants.h"
#include "../includes/project.h"

void print_usage(const char *prog_name)
{
    printf("Usage: %s <ARGUMENTS> \n", prog_name);
    printf("\n");
    printf(BOLD "Example Project.\n" RESET);
    printf("\n");
    printf("Options:\n");
    printf("  -h, --help       Show this help message\n");
}

int main(int argc, char *argv[])
{
    init_logger(.level = LOG_INFO, .time = true, .color = true, .time_color = true);

    mkdir_if_not_exists(log_folder);
    init_logger_logfile("%s/%s_%s.log", log_folder, project, DATE);

    const char *prog_name = shift(argc, argv);

    for (int i = 0; i < argc; i++) {
        // Check for help flag
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(prog_name);
            return EXIT_SUCCESS;
        }
        // NOTE: here could go more cli flags of the project
    }

    // NOTE: here goes the main functionality of the project

    while (argc > 0) {
        const char *arg = shift(argc, argv);
        info("Processing argument: %s\n", arg);
    }

    return EXIT_SUCCESS;
}
