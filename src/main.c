#include <stdio.h>
#include <string.h>
#include "core/convert.h"
#include "core/compress.h"
#include "formats/image.h"

void print_usage(const char *prog) {
    printf("Usage: %s <command> [options]\n", prog);
    printf("  convert <input> <output>     Convert file format\n");
    printf("  compress <input> [output]    Compress file\n");
    printf("  -h, --help                   Show help\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) { print_usage(argv[0]); return 1; }

    if (strcmp(argv[1], "convert") == 0 && argc >= 4) {
        // return convert_file(argv[2], argv[3]);
        return img_to_webp(argv[2], argv[3]);
    } else if (strcmp(argv[1], "compress") == 0 && argc >= 3) {
        const char *out = argc >= 4 ? argv[3] : NULL;
        // return compress_file(argv[2], out);
        return 1;
    }

    print_usage(argv[0]);
    return 1;
}