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

int size() {
    String str = {0};
    String sfiles = {0};
    String ifiles = {0};

    size_t total_size = 0;

    if (!read_dir_recursive(src_folder, &sfiles))    return EXIT_FAILURE;
    if (!read_dir_recursive(header_folder, &ifiles)) return EXIT_FAILURE;

    for (size_t i = 0; i < sfiles.len; i++) {
        read_file(sfiles.data[i], &str);
        info("%s: %zu lines\n", sfiles.data[i], str.len);
        total_size += str.len;
        release_string(&str);
    }

    for (size_t i = 0; i < ifiles.len; i++) {
        read_file(ifiles.data[i], &str);
        info("%s: %zu lines\n", ifiles.data[i], str.len);
        total_size += str.len;
        release_string(&str);
    }

    info("Total size: %zu lines\n", total_size);

    release_string(&sfiles);
    release_string(&ifiles);

    return EXIT_SUCCESS;
}

int compile() {
    mkdir_if_not_exists(out_folder);
    mkdir_if_not_exists(bin_folder);
    String source_files = {0};
    String files = {0};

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
        push(&cmd, "-Wall", "-Wextra", "-Wno-unused-function");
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

int precommit() {
    bool precommit_not_installed = false; // TODO: implement a proper check for pre-commit installation
    if (precommit_not_installed) dead("pre-commit is not installed.\n");

    push(&cmd, "pre-commit", "run", "--all-files");
    if (!run_always(&cmd)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int test() {
    if (!test_run_all()) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int clean() {
    if (!delete_dir(out_folder)) return EXIT_FAILURE;
    if (!delete_dir(bin_folder)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int purge() {
    if (!clean()) return EXIT_FAILURE;
    if (!delete_dir(log_folder)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int usage(const char *prog_name) {
    erro("Usage: %s <command>\n", prog_name);
    erro("Commands:\n");
    erro("  "BOLD"%s"RESET" - Build the project binary\n", project);
    erro("  "BOLD"test"RESET" - Run all tests\n");
    erro("  "BOLD"size"RESET" - Calculate the size of the source code\n");
    erro("  "BOLD"clean"RESET" - Remove all build artifacts\n");
    erro("  "BOLD"purge"RESET" - Remove everything\n");
    erro("  "BOLD"precommit"RESET" - Run pre-commit hooks\n");
    return EXIT_FAILURE;
}

int main(int argc, char** argv) {
    init_logger(LOG_INFO, false, true);
    auto_rebuild(__FILE__);

    const char *prog_name = shift(argc, argv);
    if (argc == 0) return usage(prog_name);

    const char *flag = shift(argc, argv);
    if (strcmp(flag, "clean") == 0)     return clean();
    if (strcmp(flag, "purge") == 0)     return purge();
    if (strcmp(flag, "size") == 0)      return size();
    if (strcmp(flag, "test") == 0)      return test();
    if (strcmp(flag, "precommit") == 0) return precommit();
    if (strcmp(flag, project) == 0)     return compile();

    return EXIT_SUCCESS;
}
