#include <math.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdint.h>
#include "7lab2pac.h"


status_t norm_inf(const Vector *vector, size_t n, const void *params, double *result) {
    (void)params;
    if (vector == NULL || vector->coords == NULL || result == NULL || n == 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    double max = 0.0;
    for (size_t i = 0; i < n; i++) {
        max = fmax(max, fabs(vector->coords[i]));
    }
    *result = max;
    return STATUS_OK;
}


status_t norm_p(const Vector *vector, size_t n, const void *params, double *result) {
    if (vector == NULL || vector->coords == NULL || params == NULL || result == NULL || n == 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    const PNormParams *pp = (const PNormParams *)params;
    if (pp->p < 1.0 - pp->eps) {
        return STATUS_ERR_INVALID_ARG;
    }
    double sum = 0.0;
    for (size_t i = 0; i < n; i++) {
        sum += pow(fabs(vector->coords[i]), pp->p);
    }
    *result = pow(sum, 1.0 / pp->p);
    return STATUS_OK;
}


status_t norm_a(const Vector *vector, size_t n, const void *params, double *result) {
    if (vector == NULL || vector->coords == NULL || params == NULL || result == NULL || n == 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    const ANormParams *ap = (const ANormParams *)params;
    if (ap->matrix == NULL) {
        return STATUS_ERR_INVALID_ARG;
    }
    double sum = 0.0;
    for (size_t i = 0; i < n; i++) {
        double row = 0.0;
        for (size_t j = 0; j < n; j++) {
            row += ap->matrix[i * n + j] * vector->coords[j];
        }
        sum += row * vector->coords[i];
    }
    if (sum < -ap->eps) {
        return STATUS_ERR_INVALID_ARG;
    }
    *result = sqrt(fmax(sum, 0.0));
    return STATUS_OK;
}


status_t find_longest_vectors(size_t n, size_t m, size_t k, double eps, NormResult **results, ...) {
    if (n == 0 || m == 0 || k == 0 || results == NULL) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (k > SIZE_MAX / sizeof(NormResult) || m > SIZE_MAX / sizeof(size_t) || m > SIZE_MAX / sizeof(Vector)) {
        return STATUS_ERR_MEMORY;
    }
    Vector *vecs = (Vector *)malloc(m * sizeof(Vector));
    if (vecs == NULL) {
        return STATUS_ERR_MEMORY;
    }
    NormResult *res = (NormResult *)malloc(k * sizeof(NormResult));
    if (res == NULL) {
        free(vecs);
        return STATUS_ERR_MEMORY;
    }
    for (size_t t = 0; t < k; t++) {
        res[t].indices = NULL;
        res[t].count = 0;
    }
    status_t status = STATUS_OK;
    va_list ap;
    va_start(ap, results);
    for (size_t i = 0; i < m; i++) {
        vecs[i] = va_arg(ap, Vector);
    }
    for (size_t t = 0; t < k && status == STATUS_OK; t++) {
        NormFunc func = (NormFunc)va_arg(ap, GenericFunc);
        const void *params = va_arg(ap, const void *);
        if (func == NULL) {
            status = STATUS_ERR_INVALID_ARG;
            continue;
        }
        double max = 0.0;
        for (size_t i = 0; i < m && status == STATUS_OK; i++) {
            double value = 0.0;
            status = func(&vecs[i], n, params, &value);
            if (status != STATUS_OK) {
                continue;
            }
            if (i == 0 || value - max > eps) {
                max = value;
                res[t].count = 0;
            } else if (fabs(value - max) > eps) {
                continue;
            }
            size_t *tmp = (size_t *)realloc(res[t].indices, (res[t].count + 1) * sizeof(size_t));
            if (tmp == NULL) {
                status = STATUS_ERR_MEMORY;
                continue;
            }
            res[t].indices = tmp;
            res[t].indices[res[t].count] = i;
            res[t].count++;
        }
    }
    va_end(ap);
    free(vecs);
    if (status != STATUS_OK) {
        free_results(res, k);
        return status;
    }
    *results = res;
    return STATUS_OK;
}


void free_results(NormResult *results, size_t k) {
    if (results == NULL) {
        return;
    }
    for (size_t t = 0; t < k; t++) {
        free(results[t].indices);
    }
    free(results);
}