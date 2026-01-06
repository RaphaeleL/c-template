#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "../libs/build.h"

#include "../includes/constants.h"

Cmd cmd = {0};

int main(int argc, char **argv) {
    init_logger(LOG_INFO, false, true);
    auto_rebuild(__FILE__);

    String source_files = {0};
    String header_files = {0};

    // Find all .c files in src folder
    if (!read_dir_recursive(src_folder, &source_files))
        return EXIT_FAILURE;
    for (size_t i = 0; i < source_files.len; i++) {
        if (!str_ends_with(source_files.data[i], ".c"))
            continue;
        push(&cmd, "clang-format", "-i", source_files.data[i]);
        if (!run_always(&cmd)) {
            release_string(&source_files);
            release_string(&header_files);
            return EXIT_FAILURE;
        }
    }

    // Find all .h files in includes folder
    if (!read_dir_recursive(header_folder, &header_files)) {
        release_string(&source_files);
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < header_files.len; i++) {
        if (!str_ends_with(header_files.data[i], ".h"))
            continue;
        push(&cmd, "clang-format", "-i", header_files.data[i]);
        if (!run_always(&cmd)) {
            release_string(&source_files);
            release_string(&header_files);
            return EXIT_FAILURE;
        }
    }

    release_string(&source_files);
    release_string(&header_files);
    hint("Formatted all source and header files.\n");

    return EXIT_SUCCESS;
}
