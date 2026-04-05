#include "../formats/image.h"
#include "detect.h"
#include <stdio.h>
#include <string.h>

int convert_file(const char *input, const char *output, const char *target_ext) {
    File_Type fileType = detect_file_type(input);

    if(fileType == FILETYPE_UNKNOWN) {
        fprintf(stderr, "Error: Unknown input file format.\n");
        return -1;
    }

    switch (fileType)
    {
    case FILETYPE_JPEG:
    case FILETYPE_PNG:
        if (strcmp(target_ext, "webp") == 0) {
            return img_to_webp(input, output);
        }
        break;
    
    default:
        break;
    }
}