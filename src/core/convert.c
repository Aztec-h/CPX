#include "../formats/image.h"
#include "detect.h"

int covert_file(const char *filename, const char *output_format) {
    File_Type file_type = detect_file_type(filename);
    switch (file_type) {
        case FILETYPE_JPEG:
            return img_to_webp(filename, output_format);
            break;
        default:
            return -1;
    }

    return -1;
}
