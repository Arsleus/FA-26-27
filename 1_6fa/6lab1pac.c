#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <math.h>
#include "6lab1pac.h"

#define MIN_POLYGON_VERTICES 3

status_t polygon_is_convex_array(const point_t *points, size_t count, double eps, int *result) {
    if (points == NULL || result == NULL || !isfinite(eps) || !(eps > 0.0)) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (count < (size_t)MIN_POLYGON_VERTICES) {
        return STATUS_ERR_INVALID_ARG;
    }
    for (size_t i = 0; i < count; i++) {
        if (!isfinite(points[i].x) || !isfinite(points[i].y)) {
            return STATUS_ERR_INVALID_ARG;
        }
    }
    const double full_turn = 2.0 * acos(-1.0);
    int has_positive = 0;
    int has_negative = 0;
    double total_angle = 0.0;
    for (size_t i = 0; i < count; i++) {
        const point_t a = points[i];
        const point_t b = points[(i + 1) % count];
        const point_t c = points[(i + 2) % count];
        const double abx = b.x - a.x;
        const double aby = b.y - a.y;
        const double bcx = c.x - b.x;
        const double bcy = c.y - b.y;
        const double cross = abx * bcy - aby * bcx;
        const double dot = abx * bcx + aby * bcy;
        if (cross > eps) {
            has_positive = 1;
        } else if (cross < -eps) {
            has_negative = 1;
        }
        total_angle += atan2(cross, dot);
    }
    if (!has_positive && !has_negative) {
        return STATUS_ERR_DEGENERATE;
    }
    if (has_positive && has_negative) {
        *result = 0;
        return STATUS_OK;
    }
    *result = (fabs(fabs(total_angle) - full_turn) <= eps) ? 1 : 0;
    return STATUS_OK;
}

status_t polygon_is_convex(int *result, double eps, int count, ...) {
    if (result == NULL || count < MIN_POLYGON_VERTICES) {
        return STATUS_ERR_INVALID_ARG;
    }
    const size_t vertices = (size_t)count;
    if (vertices > SIZE_MAX / sizeof(point_t)) {
        return STATUS_ERR_MEMORY;
    }
    point_t *points = (point_t *)malloc(vertices * sizeof(point_t));
    if (points == NULL) {
        return STATUS_ERR_MEMORY;
    }
    va_list args;
    va_start(args, count);
    for (size_t i = 0; i < vertices; i++) {
        points[i].x = va_arg(args, double);
        points[i].y = va_arg(args, double);
    }
    va_end(args);
    const status_t status = polygon_is_convex_array(points, vertices, eps, result);
    free(points);
    return status;
}

status_t polynomial_value(double *result, double x, int degree, ...) {
    if (result == NULL || !isfinite(x) || degree < 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    const size_t terms = (size_t)degree + 1;
    status_t status = STATUS_OK;
    double value = 0.0;
    va_list args;
    va_start(args, degree);
    for (size_t i = 0; i < terms; i++) {
        const double coefficient = va_arg(args, double);
        if (!isfinite(coefficient)) {
            status = STATUS_ERR_INVALID_ARG;
            break;
        }
        value = value * x + coefficient;
        if (!isfinite(value)) {
            status = STATUS_ERR_OVERFLOW;
            break;
        }
    }
    va_end(args);
    if (status == STATUS_OK) {
        *result = value + 0.0;
    }
    return status;
}

#define MIN_BASE 2
#define MAX_BASE 36
#define DECIMAL_DIGITS 10

status_t parse_number_in_base(const char *str, int base, unsigned long long *value) {
    if (str == NULL || value == NULL || base < MIN_BASE || base > MAX_BASE) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (str[0] == '\0') {
        return STATUS_ERR_FORMAT;
    }
    const unsigned long long base_value = (unsigned long long)base;
    unsigned long long result = 0;
    for (size_t i = 0; str[i] != '\0'; i++) {
        const char symbol = str[i];
        unsigned long long digit = 0;
        if (symbol >= '0' && symbol <= '9') {
            digit = (unsigned long long)(symbol - '0');
        } else if (symbol >= 'A' && symbol <= 'Z') {
            digit = (unsigned long long)(symbol - 'A') + (unsigned long long)DECIMAL_DIGITS;
        } else if (symbol >= 'a' && symbol <= 'z') {
            digit = (unsigned long long)(symbol - 'a') + (unsigned long long)DECIMAL_DIGITS;
        } else {
            return STATUS_ERR_FORMAT;
        }
        if (digit >= base_value) {
            return STATUS_ERR_FORMAT;
        }
        if (result > (ULLONG_MAX - digit) / base_value) {
            return STATUS_ERR_OVERFLOW;
        }
        result = result * base_value + digit;
    }
    *value = result;
    return STATUS_OK;
}

status_t is_kaprekar(unsigned long long number, int base, int *result) {
    if (result == NULL || base < MIN_BASE || base > MAX_BASE) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (number == 0) {
        *result = 0;
        return STATUS_OK;
    }
    if (number > ULLONG_MAX / number) {
        return STATUS_ERR_OVERFLOW;
    }
    const unsigned long long square = number * number;
    const unsigned long long base_value = (unsigned long long)base;
    unsigned long long divisor = base_value;
    int found = 0;
    for (;;) {
        const unsigned long long left = square / divisor;
        const unsigned long long right = square % divisor;
        if (right > 0 && left + right == number) {
            found = 1;
            break;
        }
        if (left == 0) {
            break;
        }
        if (divisor > ULLONG_MAX / base_value) {
            break;
        }
        divisor *= base_value;
    }
    *result = found;
    return STATUS_OK;
}

status_t find_kaprekar_numbers(const char ***result, size_t *result_count, int base, int count, ...) {
    if (result == NULL || result_count == NULL || base < MIN_BASE || base > MAX_BASE || count < 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    const char **found = NULL;
    size_t found_count = 0;
    status_t status = STATUS_OK;
    va_list args;
    va_start(args, count);
    for (int i = 0; i < count; i++) {
        const char *str = va_arg(args, const char *);
        unsigned long long number = 0;
        int is_match = 0;
        status = parse_number_in_base(str, base, &number);
        if (status == STATUS_OK) {
            status = is_kaprekar(number, base, &is_match);
        }
        if (status != STATUS_OK) {
            break;
        }
        if (is_match) {
            if (found_count + 1 > SIZE_MAX / sizeof(const char *)) {
                status = STATUS_ERR_MEMORY;
                break;
            }
            const char **grown = (const char **)realloc(found, (found_count + 1) * sizeof(const char *));
            if (grown == NULL) {
                status = STATUS_ERR_MEMORY;
                break;
            }
            found = grown;
            found[found_count] = str;
            found_count++;
        }
    }
    va_end(args);
    if (status != STATUS_OK) {
        free(found);
        return status;
    }
    *result = found;
    *result_count = found_count;
    return STATUS_OK;
}

status_t geometric_mean(double *result, double eps, int count, ...) {
    if (result == NULL || !isfinite(eps) || !(eps > 0.0) || count <= 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    double log_sum = 0.0;
    int has_zero = 0;
    status_t status = STATUS_OK;
    va_list args;
    va_start(args, count);
    for (int i = 0; i < count; i++) {
        const double value = va_arg(args, double);
        if (!isfinite(value) || value < -eps) {
            status = STATUS_ERR_INVALID_ARG;
            break;
        }
        if (fabs(value) <= eps) {
            has_zero = 1;
        } else {
            log_sum += log(value);
        }
    }
    va_end(args);
    if (status != STATUS_OK) {
        return status;
    }
    if (has_zero) {
        *result = 0.0;
        return STATUS_OK;
    }
    *result = exp(log_sum / (double)count);
    return STATUS_OK;
}

static status_t fast_power_unsigned(double base, unsigned int exponent, double *result) {
    if (exponent == 0u) {
        *result = 1.0;
        return STATUS_OK;
    }
    double half = 0.0;
    const status_t status = fast_power_unsigned(base, exponent / 2u, &half);
    if (status != STATUS_OK) {
        return status;
    }
    double value = half * half;
    if (exponent % 2u != 0u) {
        value *= base;
    }
    if (!isfinite(value)) {
        return STATUS_ERR_OVERFLOW;
    }
    *result = value;
    return STATUS_OK;
}

status_t power_integer(double number, int exponent, double eps, double *result) {
    if (result == NULL || !isfinite(number) || !isfinite(eps) || !(eps > 0.0)) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (exponent < 0 && fabs(number) <= eps) {
        return STATUS_ERR_INVALID_ARG;
    }
    unsigned int magnitude = 0u;
    if (exponent >= 0) {
        magnitude = (unsigned int)exponent;
    } else {
        magnitude = (unsigned int)(-(exponent + 1)) + 1u;
    }
    double power = 0.0;
    const status_t status = fast_power_unsigned(number, magnitude, &power);
    if (status != STATUS_OK) {
        return status;
    }
    if (exponent < 0) {
        power = 1.0 / power;
    }
    if (!isfinite(power)) {
        return STATUS_ERR_OVERFLOW;
    }
    *result = power + 0.0;
    return STATUS_OK;
}

status_t bisection_root(double left, double right, double eps, double (*function)(double), double *root) {
    if (function == NULL || root == NULL || !isfinite(left) || !isfinite(right) || !isfinite(eps) || !(eps > 0.0)) {
        return STATUS_ERR_INVALID_ARG;
    }
    const double width = right - left;
    if (!isfinite(width) || width < -eps) {
        return STATUS_ERR_INVALID_ARG;
    }
    const double left_value = function(left);
    const double right_value = function(right);
    if (!isfinite(left_value) || !isfinite(right_value)) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (fabs(left_value) <= eps) {
        *root = left + 0.0;
        return STATUS_OK;
    }
    if (fabs(right_value) <= eps) {
        *root = right + 0.0;
        return STATUS_OK;
    }
    const int left_positive = left_value > eps;
    if (left_positive == (right_value > eps)) {
        return STATUS_ERR_NO_ROOT;
    }
    size_t steps = 0;
    if (width > eps) {
        const double ratio = width / eps;
        if (!isfinite(ratio)) {
            return STATUS_ERR_INVALID_ARG;
        }
        steps = (size_t)ceil(log2(ratio));
    }
    for (size_t i = 0; i < steps; i++) {
        const double middle = left + (right - left) / 2.0;
        const double value = function(middle);
        if (!isfinite(value)) {
            return STATUS_ERR_INVALID_ARG;
        }
        if (fabs(value) <= eps) {
            *root = middle + 0.0;
            return STATUS_OK;
        }
        if ((value > eps) == left_positive) {
            left = middle;
        } else {
            right = middle;
        }
    }
    const double final_root = left + (right - left) / 2.0;
    const double final_value = function(final_root);
    if (!isfinite(final_value) || fabs(final_value) - fmax(fabs(left_value), fabs(right_value)) > eps) {
        return STATUS_ERR_NO_ROOT;
    }
    *root = final_root + 0.0;
    return STATUS_OK;
}