#ifndef LAB10PAC2_H
#define LAB10PAC2_H

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_MEMORY,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_INVALID_DATA
} status_t;

status_t shift_polynomial(double eps, double a, double **out_coeffs, int degree, ...);
void free_coeffs(double *coeffs);

#endif