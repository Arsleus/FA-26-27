#include "5lab1pac.h"
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <float.h>

#define INITIAL_INTERVALS 4UL

status_t parse_double(const char *str, double *result) {
    char *endptr = NULL;
    double value;

    if (str == NULL || result == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (*str == '\0' || isspace((unsigned char)*str)) {
        return STATUS_ERR_INPUT;
    }
    value = strtod(str, &endptr);
    if (*endptr != '\0') {
        return STATUS_ERR_INPUT;
    }
    if (!isfinite(value)) {
        return STATUS_ERR_OVERFLOW;
    }
    *result = value;
    return STATUS_OK;
}

status_t sum_exp(double x, double eps, double *result) {
    double term = 1.0;
    double sum = 1.0;
    unsigned long n = 0;

    if (result == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x) || !isfinite(eps) || eps <= 0.0) {
        return STATUS_ERR_RANGE;
    }
    while (fabs(term) > eps) {
        n++;
        term = term * x / (double)n;
        sum += term;
        if (!isfinite(sum)) {
            return STATUS_ERR_OVERFLOW;
        }
    }
    *result = sum;
    return STATUS_OK;
}

status_t sum_cos(double x, double eps, double *result) {
    double term = 1.0;
    double sum = 1.0;
    double two_n;
    unsigned long n = 0;

    if (result == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x) || !isfinite(eps) || eps <= 0.0) {
        return STATUS_ERR_RANGE;
    }
    while (fabs(term) > eps) {
        n++;
        two_n = 2.0 * (double)n;
        term = -term * x * x / ((two_n - 1.0) * two_n);
        sum += term;
        if (!isfinite(sum)) {
            return STATUS_ERR_OVERFLOW;
        }
    }
    *result = sum;
    return STATUS_OK;
}

status_t sum_series_c(double x, double eps, double *result) {
    double term = 1.0;
    double sum = 1.0;
    double nd;
    unsigned long n = 0;

    if (result == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x) || !isfinite(eps) || eps <= 0.0) {
        return STATUS_ERR_RANGE;
    }
    if (1.0 - fabs(x) < eps) {
        return STATUS_ERR_DIVERGES;
    }
    while (fabs(term) > eps) {
        n++;
        nd = (double)n;
        term = term * 9.0 * nd * nd * x * x / ((3.0 * nd - 1.0) * (3.0 * nd - 2.0));
        sum += term;
        if (!isfinite(sum)) {
            return STATUS_ERR_OVERFLOW;
        }
    }
    *result = sum;
    return STATUS_OK;
}

status_t sum_series_d(double x, double eps, double *result) {
    double term = 1.0;
    double sum = 0.0;
    double two_n;
    unsigned long n = 0;

    if (result == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x) || !isfinite(eps) || eps <= 0.0) {
        return STATUS_ERR_RANGE;
    }
    if (1.0 - fabs(x) < eps) {
        return STATUS_ERR_DIVERGES;
    }
    while (fabs(term) > eps) {
        n++;
        two_n = 2.0 * (double)n;
        term = -term * x * x * (two_n - 1.0) / two_n;
        sum += term;
        if (!isfinite(sum)) {
            return STATUS_ERR_OVERFLOW;
        }
    }
    *result = sum;
    return STATUS_OK;
}

status_t integrate_simpson(func_t f, double a, double b, double eps, double *result) {
    size_t n = (size_t)INITIAL_INTERVALS;
    size_t max_n = (size_t)(1.0 / sqrt(DBL_EPSILON));
    size_t i;
    double h;
    double x;
    double y;
    double fa;
    double fb;
    double odd;
    double even;
    double prev = 0.0;
    double cur = 0.0;
    int has_prev = 0;
    status_t status;

    if (f == NULL || result == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(a) || !isfinite(b) || !isfinite(eps) || eps < DBL_EPSILON || b - a < eps) {
        return STATUS_ERR_RANGE;
    }
    status = f(a, &fa);
    if (status != STATUS_OK) {
        return status;
    }
    status = f(b, &fb);
    if (status != STATUS_OK) {
        return status;
    }
    for (;;) {
        h = (b - a) / (double)n;
        odd = 0.0;
        even = 0.0;
        for (i = 1; i < n; i++) {
            x = a + (double)i * h;
            status = f(x, &y);
            if (status != STATUS_OK) {
                return status;
            }
            if (i % 2 == 0) {
                even += y;
            } else {
                odd += y;
            }
        }
        cur = h / 3.0 * (fa + fb + 4.0 * odd + 2.0 * even);
        if (!isfinite(cur)) {
            return STATUS_ERR_OVERFLOW;
        }
        if (has_prev && fabs(cur - prev) / 15.0 < eps) {
            break;
        }
        has_prev = 1;
        prev = cur;
        if (n > max_n / 2) {
            return STATUS_ERR_OVERFLOW;
        }
        n *= 2;
    }
    *result = cur;
    return STATUS_OK;
}

status_t integrand_a(double x, double *y) {
    if (y == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x)) {
        return STATUS_ERR_RANGE;
    }
    if (fabs(x) < DBL_EPSILON) {
        *y = 1.0;
        return STATUS_OK;
    }
    *y = log1p(x) / x;
    return STATUS_OK;
}

status_t integrand_b(double x, double *y) {
    if (y == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x)) {
        return STATUS_ERR_RANGE;
    }
    *y = exp(-x * x / 2.0);
    return STATUS_OK;
}

status_t integrand_c(double t, double *y) {
    if (y == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(t) || t < -DBL_EPSILON) {
        return STATUS_ERR_RANGE;
    }
    if (fabs(t) < DBL_EPSILON) {
        *y = 0.0;
        return STATUS_OK;
    }
    *y = -4.0 * t * log(t);
    return STATUS_OK;
}

status_t integrand_d(double x, double *y) {
    if (y == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (!isfinite(x) || x < -DBL_EPSILON) {
        return STATUS_ERR_RANGE;
    }
    if (fabs(x) < DBL_EPSILON) {
        *y = 1.0;
        return STATUS_OK;
    }
    *y = pow(x, x);
    return STATUS_OK;
}