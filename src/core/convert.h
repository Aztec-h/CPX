#ifndef CONVERT_H
#define CONVERT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "detect.h"

int convert_file(const char *input, const char *output, const char *target_ext);

int handle_image_conversion(const char *input, const char *output);
int handle_video_extraction(const char *input, const char *output);

#ifdef __cplusplus
}
#endif


#endif
