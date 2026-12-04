#ifndef LAB1_4_H
#define LAB1_4_H

#include <stdio.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_ARGC,
    STATUS_ERR_MEMORY,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_INVALID_DATA,
    STATUS_ERR_FILE_OPEN,
    STATUS_ERR_FILE_READ,
    STATUS_ERR_FILE_WRITE,
    STATUS_ERR_SAME_FILE,
    STATUS_ERR_INTERNAL
} status_t;

status_t process_stream(FILE *input_stream, FILE *output_stream, char mode);
status_t build_output_path(const char *input_path, const char *output_path, char **out_path);
void free_path(char *path);

#endif