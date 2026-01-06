#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#define QOLDEF static
#include "../libs/build.h"

#include "../includes/constants.h"

#include "../test/test_foo.h"

Cmd cmd = {0};

int main(int argc, char **argv)
{
    init_logger(LOG_INFO, false, true);
    auto_rebuild(__FILE__);

    if (!test_run_all()) return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
