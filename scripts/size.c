#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "../libs/build.h"

#include "../includes/constants.h"

Cmd cmd = {0};

int main(int argc, char **argv)
{
    init_logger(LOG_INFO, false, true);
    auto_rebuild(__FILE__);

    size_t total_size = 0;
    const char *folders[] = {src_folder, header_folder};
    for (size_t i = 0; i < ARRAY_LEN(folders); i++) {
        String files = {0};
        if (!read_dir_recursive(folders[i], &files))
            return EXIT_FAILURE;
        for (size_t j = 0; j < files.len; j++) {
            String lines = {0};
            if (!read_file(files.data[j], &lines)) {
                release_string(&lines);
                continue;
            }
            size_t file_statements = 0;
            for (size_t k = 0; k < lines.len; k++) {
                for (const char *p = lines.data[k]; *p; p++) {
                    if (*p == ';' || *p == '{')
                        file_statements++;
                }
            }
            info("%s: %zu statements\n", files.data[j], file_statements);
            total_size += file_statements;
            release_string(&lines);
        }
        release_string(&files);
    }
    info("Total size: %zu statements\n", total_size);

    return EXIT_SUCCESS;
}
