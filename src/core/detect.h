#ifndef DETECT_H
#define DETECT_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FILETYPE_JPEG,
    FILETYPE_UNKNOWN
} File_Type;


File_Type detect_file_type(const char *filename);

#ifdef __cplusplus
}
#endif


#endif