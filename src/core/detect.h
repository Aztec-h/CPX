#ifndef DETECT_H
#define DETECT_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FILETYPE_JPEG,
    FILETYPE_PNG,
    FILETYPE_GIF,
    FILETYPE_MP4,
    FILETYPE_MP3,
    FILETYPE_PDF,
    FILETYPE_PPTX,
    FILETYPE_DOCX,
    FILETYPE_SVG,
    FILETYPE_UNKNOWN
} File_Type;

File_Type detect_file_type(const char *filename);

#ifdef __cplusplus
}
#endif


#endif