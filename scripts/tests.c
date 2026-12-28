#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#define QOLDEF static inline
#include "../libs/build.h"

#include "../includes/constants.h"
#include "../test/test_foo.h"

Cmd cmd = {0};

int main(void) {
    init_logger(.level=LOG_INFO, .time=true, .color=false);
    if (!test_run_all()) return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
