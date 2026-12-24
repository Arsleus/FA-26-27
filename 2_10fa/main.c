#include <stdio.h>
#include <stdlib.h>
#include "10lab2pac.h"

#define EPS 0.00001
#define A 2.0
#define N 2
#define CNT ((size_t)N + 1)

static void print_coeffs(const double *coeffs, size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("g%zu = %g\n", i, coeffs[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        fprintf(stderr, "Использование: %s\n", argv[0]);
        return 1;
    }

    double *coeffs = NULL;

    status_t st = shift_polynomial(EPS, A, &coeffs, N, 1.0, 0.0, 1.0);
    if (st == STATUS_ERR_MEMORY) {
        fprintf(stderr, "Ошибка: недостаточно памяти\n");
        return 1;
    } else if (st != STATUS_OK) {
        fprintf(stderr, "Ошибка выполнения (код %d)\n", st);
        return 1;
    }
    printf("f = 1 + x^2, a = 2\n");
    print_coeffs(coeffs, CNT);
    free_coeffs(coeffs);
    coeffs = NULL;
    return 0;
}