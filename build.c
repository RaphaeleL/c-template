#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "./libs/build.h"

#include "test/test_foo.h"

Cmd cmd = {0};

int size() {
    String str = {0};
    String sfiles = {0};
    String ifiles = {0};

    size_t total_size = 0;

    if (!get_files_in_dir("src", &sfiles))      return EXIT_FAILURE;
    if (!get_files_in_dir("includes", &ifiles)) return EXIT_FAILURE;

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

int project(const char *target, const char *source_files[][2], size_t num_files) {
    mkdir_if_not_exists("out");
    mkdir_if_not_exists("bin");

    for (size_t i = 0; i < num_files; i++) {
        push(&cmd, "cc", "-c", source_files[i][0]);
        push(&cmd, "-std=gnu11", "-O2", "-g");
        push(&cmd, "-Wall", "-Wextra", "-Wno-unused-function");
        push(&cmd, "-o", source_files[i][1]);
        if (!run(&cmd)) return EXIT_FAILURE;
    }

    push(&cmd, "cc", "-std=gnu11", "-Wall", "-Wextra", "-O2", "-g");
    for (size_t i = 0; i < num_files; i++) push(&cmd, source_files[i][1]);
    push(&cmd, "-lm", "-o", target);

    if (!run_always(&cmd)) return EXIT_FAILURE;

    hint("Built `%s` successfully.\n", target);

    return EXIT_SUCCESS;
}

int precommit() {
    // TODO: make sure pre-commit is installed
    push(&cmd, "pre-commit", "run", "--all-files");
    if (!run_always(&cmd)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int test() {
    return test_run_all();
    return EXIT_SUCCESS;
}

int clean() {
    if (!delete_dir("out")) return EXIT_FAILURE;
    if (!delete_dir("bin")) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int purge() {
    if (!clean()) return EXIT_FAILURE;
    if (!delete_dir("logs")) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int usage(const char *prog_name) {
    erro("Usage: %s <command>\n", prog_name);
    erro("Commands:\n");
    erro("  project      Build the project binary\n");
    erro("  test         Run all tests\n");
    erro("  size         Calculate the size of the source code\n");
    erro("  precommit    Run pre-commit hooks\n");
    erro("  clean        Remove all build artifacts\n");
    erro("  purge        Remove everything\n");
    return EXIT_FAILURE;
}

int main(int argc, char** argv) {
    init_logger(LOG_INFO, false, true);
    auto_rebuild_plus("build.c", "build.h");

    const char *target = "bin/project";
    const char *source_files[][2] = {
        {"src/project.c", "out/project.o"},
        // NOTE: add more source files here as needed
    };

    const char *prog_name = shift(argc, argv);
    if (argc == 0) return usage(prog_name);

    const char *flag = shift(argc, argv);
    if (strcmp(flag, "clean") == 0)   return clean();
    if (strcmp(flag, "purge") == 0)   return purge();
    if (strcmp(flag, "size") == 0)    return size();
    if (strcmp(flag, "test") == 0)    return test();
    if (strcmp(flag, "precommit") == 0)  return precommit();
    if (strcmp(flag, "project") == 0) return project(target, source_files, ARRAY_LEN(source_files));

    return EXIT_SUCCESS;
}
