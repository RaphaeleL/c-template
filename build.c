#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "./libs/build.h"

#include "test/test_foo.h"           // NOTE: 'test_foo.h' is just an example file, should be renamed

#define project       "project"      // NOTE: rename 'project' to your actual project's name
#define target        "bin/project"  // NOTE: rename 'project' to your actual project's name
#define src_folder    "src"
#define header_folder "includes"
#define out_folder    "out"
#define bin_folder    "bin"
#define log_folder    "logs"

Cmd cmd = {0};

int main() {
    // Init the build tool itself
    init_logger(.level=LOG_INFO, .time=true, .color=false);
    auto_rebuild(__FILE__);

    // Prepare everything
    mkdir_if_not_exists(out_folder);
    mkdir_if_not_exists(bin_folder);
    String source_files = {0};
    String script_files = {0};
    String files = {0};

    // Compile the Scripts Folder
    if (!read_dir_recursive("scripts", &script_files)) return EXIT_FAILURE;
    for (size_t i = 0; i < script_files.len; i++) {
        if (!str_ends_with(script_files.data[i], ".c")) continue;
        char *output_path = str_replace(script_files.data[i], "scripts/", "bin/");
        output_path = str_replace(output_path, ".c", "");
        cmd = default_c_build(script_files.data[i], output_path);
        if (!run_always(&cmd)) {
            release_string(&script_files);
            return EXIT_FAILURE;
        }
        free((void *)output_path);
    }

    // Compile the Source Folder
    if (!read_dir_recursive(src_folder, &source_files)) return EXIT_FAILURE;
    for (size_t i = 0; i < source_files.len; i++) {
        if (!str_ends_with(source_files.data[i], ".c")) continue;
        char* temp = str_replace(source_files.data[i], ".c", ".o");
        char* new_path = str_replace(temp, src_folder, out_folder);
        if (!temp || !new_path) {
            if (temp) free((void*)temp);
            if (new_path) free((void*)new_path);
            continue;
        }
        push(&cmd, "cc", "-c", source_files.data[i]);
        push(&cmd, "-std=gnu11", "-O2", "-g");
        push(&cmd, "-Wall", "-Wextra");
        push(&cmd, "-o", new_path);
        if (!run(&cmd)) {
            free((void*)temp);
            free((void*)new_path);
            release_string(&source_files);
            release_string(&files);
            return EXIT_FAILURE;
        }
        free((void*)temp);
        push(&files, new_path);
    }

    release_string(&source_files);

    // Link the Source Folder Output
    push(&cmd, "cc", "-std=gnu11", "-Wall", "-Wextra", "-O2", "-g");
    for (size_t i = 0; i < files.len; i++) push(&cmd, files.data[i]);
    push(&cmd, "-lm", "-o", target);
    if (!run_always(&cmd)) {
        release_string(&files);
        return EXIT_FAILURE;
    }
    release_string(&files);
    hint("Built `%s` successfully.\n", target);

    return EXIT_SUCCESS;
}
