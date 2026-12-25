#ifndef LAB1_5_PAC_H
#define LAB1_5_PAC_H

#include <stddef.h>

typedef enum {
    STATUS_OK,
    STATUS_ERR_ARGS,
    STATUS_ERR_INPUT,
    STATUS_ERR_RANGE,
    STATUS_ERR_DIVERGES,
    STATUS_ERR_OVERFLOW
} status_t;

typedef status_t (*func_t)(double x, double *y);

status_t parse_double(const char *str, double *result);
status_t sum_exp(double x, double eps, double *result);
status_t sum_cos(double x, double eps, double *result);
status_t sum_series_c(double x, double eps, double *result);
status_t sum_series_d(double x, double eps, double *result);
status_t integrate_simpson(func_t f, double a, double b, double eps, double *result);

status_t integrand_a(double x, double *y);
status_t integrand_b(double x, double *y);
status_t integrand_c(double t, double *y);
status_t integrand_d(double x, double *y);

#endif