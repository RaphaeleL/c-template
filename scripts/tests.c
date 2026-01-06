#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#define QOLDEF static
#include "../libs/build.h"

#include "../includes/constants.h"

Cmd cmd = {0};

int main(int argc, char **argv)
{
    init_logger(LOG_INFO, false, true);
    auto_rebuild(__FILE__);

    mkdir_if_not_exists(bin_folder);

    // Detect OpenSSL paths (try common locations)
    const char *openssl_include = NULL;
    const char *openssl_lib = NULL;
    const char *zlib_lib = NULL;

    // Check for Homebrew OpenSSL (macOS)
    if (file_exists("/opt/homebrew/include/openssl/evp.h")) {
        openssl_include = "-I/opt/homebrew/include";
        openssl_lib = "-L/opt/homebrew/lib";
        zlib_lib = "-L/opt/homebrew/lib";
    }
    // Check for standard system OpenSSL
    else if (file_exists("/usr/include/openssl/evp.h") ||
             file_exists("/usr/local/include/openssl/evp.h")) {
        // System OpenSSL, no special paths needed
        zlib_lib = ""; // Assume system zlib is available
    }

    push(&cmd, "cc", "test/unittests.c", "src/node.c", "src/onion.c", "src/key_exchange.c",
         "src/infile.c", "src/compression.c");
    push(&cmd, "-Iincludes", "-Ilibs");
    if (openssl_include)
        push(&cmd, openssl_include);
    push(&cmd, "-lpthread");
    if (openssl_lib)
        push(&cmd, openssl_lib);
    if (zlib_lib)
        push(&cmd, zlib_lib);
    push(&cmd, "-lssl", "-lcrypto", "-lz");
    push(&cmd, "-std=gnu11", "-Wall", "-Wextra", "-O2", "-g");
    push(&cmd, "-o", "bin/unittests");
    if (!run_always(&cmd))
        return EXIT_FAILURE;

    hint("Built `bin/unittests` successfully.\n");

    push(&cmd, "./bin/unittests");
    if (!run_always(&cmd))
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
