#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "../libs/build.h"

#include "../includes/constants.h"

int main(int argc, char **argv) {
    init_logger(LOG_INFO, false, true);
    auto_rebuild(__FILE__);

    if (!delete_dir(out_folder)) return EXIT_FAILURE;
    if (!delete_dir(bin_folder)) return EXIT_FAILURE;
    if (!delete_dir(log_folder)) return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
