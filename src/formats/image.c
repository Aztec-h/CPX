#include <stdio.h>
#include <stdlib.h>
#include "image.h"
#include "../core/detect.h"

int img_to_webp(const char *input, const char *output) {
    File_Type file_type = detect_file_type(input);
    if (file_type != FILETYPE_JPEG && file_type != FILETYPE_PNG) {
        // perror("there something wrong here gng");
        return -1; // error
    }
    char command[512];
    snprintf(command, sizeof(command), "cwebp \"%s\" -o \"%s\"", input, output);
    int result = system(command);

    return result;
}

