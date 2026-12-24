#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "10lab2pac.h"

status_t shift_polynomial(double eps, double a, double **out_coeffs, int degree, ...) {
    if (out_coeffs == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    if (degree < 0 || eps < 0.0) {
        return STATUS_ERR_INVALID_DATA;
    }
    size_t count = (size_t)degree + 1;
    if (count > SIZE_MAX / sizeof(double)) {
        return STATUS_ERR_OVERFLOW;
    }
    double *coeffs = (double *)malloc(count * sizeof(double));
    if (coeffs == NULL) {
        return STATUS_ERR_MEMORY;
    }
    va_list args;
    va_start(args, degree);
    for (size_t i = 0; i < count; i++) {
        coeffs[i] = va_arg(args, double);
    }
    va_end(args);
    for (size_t i = 0; i < count; i++) {
        for (size_t j = count - 1; j > i; j--) {
            coeffs[j - 1] += a * coeffs[j];
        }
    }

    for (size_t i = 0; i < count; i++) {
        if (fabs(coeffs[i]) <= eps) {
            coeffs[i] = 0.0;
        }
    }

    *out_coeffs = coeffs;
    return STATUS_OK;
}

void free_coeffs(double *coeffs) {
    free(coeffs);
}