#ifndef LAB1_6_PAC_H
#define LAB1_6_PAC_H

#include <stddef.h>

typedef enum {
    STATUS_OK,
    STATUS_ERR_INVALID_ARG,
    STATUS_ERR_MEMORY,
    STATUS_ERR_DEGENERATE,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_FORMAT,
    STATUS_ERR_NO_ROOT
} status_t;

typedef struct {
    double x;
    double y;
} point_t;

status_t polygon_is_convex_array(const point_t *points, size_t count, double eps, int *result);
status_t polygon_is_convex(int *result, double eps, int count, ...);
status_t polynomial_value(double *result, double x, int degree, ...);
status_t parse_number_in_base(const char *str, int base, unsigned long long *value);
status_t is_kaprekar(unsigned long long number, int base, int *result);
status_t find_kaprekar_numbers(const char ***result, size_t *result_count, int base, int count, ...);
status_t geometric_mean(double *result, double eps, int count, ...);
status_t power_integer(double number, int exponent, double eps, double *result);
status_t bisection_root(double left, double right, double eps, double (*function)(double), double *root);

#endif