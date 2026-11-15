#include "2lab3pac.h"
#include <stdlib.h>
#include <stdint.h>

static int cmp_talk_start(const void *a, const void *b) {
    const Talk *t1 = (const Talk *)a;
    const Talk *t2 = (const Talk *)b;
    
    if (t1->start_time < t2->start_time) return -1;
    if (t1->start_time > t2->start_time) return 1;
    
    if (t1->finish_time < t2->finish_time) return -1;
    if (t1->finish_time > t2->finish_time) return 1;
    
    return 0;
}

status_t find_max_talks(const Talk *talks, size_t count, size_t halls, size_t *out_max) {
    if (talks == NULL || out_max == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    *out_max = 0;

    if (count == 0 || halls == 0) {
        return STATUS_OK;
    }

    if (halls > SIZE_MAX / sizeof(unsigned int)) {
        return STATUS_ERR_OVERFLOW;
    }

    Talk *sorted_talks = (Talk *)malloc(count * sizeof(Talk));
    if (sorted_talks == NULL) {
        return STATUS_ERR_MEMORY;
    }

    for (size_t i = 0; i < count; i++) {
        sorted_talks[i] = talks[i];
    }

    qsort(sorted_talks, count, sizeof(Talk), cmp_talk_start);

    unsigned int *hall_free_time = (unsigned int *)calloc(halls, sizeof(unsigned int));
    if (hall_free_time == NULL) {
        free(sorted_talks);
        return STATUS_ERR_MEMORY;
    }

    size_t scheduled_count = 0;

    for (size_t i = 0; i < count; i++) {
        size_t best_hall = SIZE_MAX;
        unsigned int max_free_time = 0;

        for (size_t j = 0; j < halls; j++) {
            if (hall_free_time[j] <= sorted_talks[i].start_time) {
                if (best_hall == SIZE_MAX || hall_free_time[j] > max_free_time) {
                    best_hall = j;
                    max_free_time = hall_free_time[j];
                }
            }
        }

        if (best_hall != SIZE_MAX) {
            hall_free_time[best_hall] = sorted_talks[i].finish_time;
            scheduled_count++;
        } else {
            size_t worst_hall = 0;
            for (size_t j = 1; j < halls; j++) {
                if (hall_free_time[j] > hall_free_time[worst_hall]) {
                    worst_hall = j;
                }
            }

            if (sorted_talks[i].finish_time < hall_free_time[worst_hall]) {
                hall_free_time[worst_hall] = sorted_talks[i].finish_time;
            }
        }
    }

    free(sorted_talks);
    free(hall_free_time);

    *out_max = scheduled_count;
    return STATUS_OK;
}