#ifndef LAB7_2PAC
#define LAB7_2PAC

#include <stddef.h>

typedef enum {
    STATUS_OK,
    STATUS_ERR_INVALID_ARG,
    STATUS_ERR_MEMORY,
    STATUS_ERR_FILE,
    STATUS_ERR_FORMAT
} status_t;

typedef struct {
    double *coords;
} Vector;

typedef struct {
    double p;
    double eps;
} PNormParams;

typedef struct {
    const double *matrix;
    double eps;
} ANormParams;

typedef struct {
    size_t *indices;
    size_t count;
} NormResult;

typedef void (*GenericFunc)(void);

typedef status_t (*NormFunc)(const Vector *vector, size_t n, const void *params, double *result);

status_t norm_inf(const Vector *vector, size_t n, const void *params, double *result);
status_t norm_p(const Vector *vector, size_t n, const void *params, double *result);
status_t norm_a(const Vector *vector, size_t n, const void *params, double *result);
status_t find_longest_vectors(size_t n, size_t m, size_t k, double eps, NormResult **results, ...);
void free_results(NormResult *results, size_t k);

#endif