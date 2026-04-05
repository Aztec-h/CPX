#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "detect.h"

typedef struct {
    File_Type type;
    const char *ext;
    unsigned char magic[4]; // Store up to 4 bytes for better detection
    size_t magic_len;
    long offset;
} TypeMap;

static const TypeMap TYPE_TABLE[] = {
    {FILETYPE_JPEG, ".jpg",  {0xFF, 0xD8, 0xFF},       3, 0},
    {FILETYPE_JPEG, ".jpeg", {0xFF, 0xD8, 0xFF},       3, 0},
    {FILETYPE_PNG,  ".png",  {0x89, 0x50, 0x4E, 0x47}, 4, 0},
    {FILETYPE_GIF,  ".gif",  {0x47, 0x49, 0x46},       3, 0},
    {FILETYPE_PDF,  ".pdf",  {0x25, 0x50, 0x44, 0x46}, 4, 0},
    {FILETYPE_DOCX, ".docx", {0x50, 0x4B, 0x03, 0x04}, 4, 0},
    {FILETYPE_PPTX, ".pptx", {0x50, 0x4B, 0x03, 0x04}, 4, 0},
    {FILETYPE_SVG,  ".svg",  {0x3C, 0x73, 0x76, 0x67}, 4, 0},
    {FILETYPE_MP3,  ".mp3",  {0x49, 0x44, 0x33},       3, 0}, // ID3 tag
    // MP4 signature 'ftyp' starts at offset 4
    {FILETYPE_MP4,  ".mp4",  {0x66, 0x74, 0x79, 0x70}, 4, 4},
};

const char* file_type_to_str(File_Type type) {
    switch (type) {
        case FILETYPE_JPEG: return "JPEG";
        case FILETYPE_PNG:  return "PNG";
        case FILETYPE_GIF:  return "GIF";
        case FILETYPE_MP4:  return "MP4";
        case FILETYPE_MP3:  return "MP3";
        case FILETYPE_PDF:  return "PDF";
        case FILETYPE_PPTX: return "PPTX";
        case FILETYPE_DOCX: return "DOCX";
        case FILETYPE_SVG:  return "SVG";
        default:            return "UNKNOWN";
    }
}

static const size_t TABLE_SIZE = sizeof(TYPE_TABLE) / sizeof(TYPE_TABLE[0]);

const char* get_extension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if(!dot || dot == filename) return "";
    return dot;
}

File_Type detect_file_type(const char *filename) {
    if(!filename) return FILETYPE_UNKNOWN;

    const char *dot = get_extension(filename);
    const TypeMap *match = NULL;
    for(size_t i=0; i <TABLE_SIZE; i++) {
        if(strcasecmp(dot, TYPE_TABLE[i].ext) == 0) {
            match = &TYPE_TABLE[i];
            break;
        }
    }
    if(!match) return FILETYPE_UNKNOWN;

    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("fopen"); // This will tell you if the path is wrong
        return FILETYPE_UNKNOWN;
    }
    // jumping from beginning to offset bytes
    if (fseek(file, match->offset, SEEK_SET) != 0) {
        fclose(file);
        return FILETYPE_UNKNOWN;
    }

    unsigned char header[4] = {0};
    size_t bytes_read = fread(header, 1, match->magic_len, file);

    fclose(file); 

    if(bytes_read < match->magic_len) return FILETYPE_UNKNOWN;
    if(memcmp(header, match->magic, match->magic_len) != 0) return FILETYPE_UNKNOWN;
    return match->type;
}

// int main(int argc, char *argv[]) {
//     if (argc > 1) {
//         const char *filename = argv[1];
//         if (detect_file_type(filename) != FILETYPE_UNKNOWN) {
//             printf("SUCCESS: '%s' is a valid file type.\n", filename);
//         } else {
//             printf("ERROR: '%s' is an unsupported or invalid file.\n", filename);
//         }
//         return 0;
//     }

//     const char *test_files[] = {"./test_mats/meow.jpeg", "./test_mats/test.exe"};
//     size_t num_tests = sizeof(test_files) / sizeof(test_files[0]);

//     printf("--- Running File Validation Tests ---\n");
//     for (size_t i = 0; i < num_tests; i++) {
//         File_Type result = detect_file_type(test_files[i]);
//         const char *status = (result != FILETYPE_UNKNOWN) ? "PASS" : "FAIL";

//         printf("[%s] %-25s -> Type: %s\n", 
//             status, 
//             test_files[i], 
//             file_type_to_str(result));

//     }

//     return 0;
// }