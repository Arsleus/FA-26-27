#ifndef LAB2_PAC3_H
#define LAB2_PAC3_H

#include <stddef.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_MEMORY,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_INVALID_DATA,
    STATUS_ERR_INTERNAL
} status_t;

typedef struct {
    unsigned int id;
    unsigned int start_time;
    unsigned int finish_time;
} Talk;

status_t find_max_talks(const Talk *talks, size_t count, size_t halls, size_t *out_max);

#endif