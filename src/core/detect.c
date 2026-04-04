#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "detect.h"


int has_jpeg_extenstion(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if(!dot) return 0;

    if(strcasecmp(dot, ".jpg") == 0 || strcasecmp(dot, ".jpeg") == 0) {
        return 1;
    }
    return 0;
}

File_Type detect_file_type(const char *filename) {
    if(!has_jpeg_extenstion(filename)) {
        return FILETYPE_UNKNOWN;
    }

    FILE *file = fopen(filename, "rb");
    if(!file) {
        return FILETYPE_UNKNOWN;
    }

    uint8_t bytes[4];
    size_t read_count = fread(bytes, 1, 3, file);
    fclose(file);

    if(read_count == 3 && bytes[0] == 0xFF && bytes[1] == 0xD8 && bytes[2] == 0xFF) {
        return FILETYPE_JPEG;
    }

    return FILETYPE_UNKNOWN;
}
