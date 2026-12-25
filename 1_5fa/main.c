#include <stdio.h>
#include <math.h>
#include <float.h>
#include "5lab1pac.h"

#define EXPECTED_ARGC 3

int main(int argc, char *argv[]) {
    status_t status = STATUS_OK;
    double eps = 0.0;
    double x = 0.0;
    double value = 0.0;
    int digits = 0;

    if (argc != EXPECTED_ARGC) {
        status = STATUS_ERR_ARGS;
    }

    if (status == STATUS_OK) {
        status = parse_double(argv[1], &eps);
    }

    if (status == STATUS_OK) {
        status = parse_double(argv[2], &x);
    }

    if (status == STATUS_OK) {
        if (eps <= 0.0) {
            status = STATUS_ERR_RANGE;
        } else {
            digits = (int)ceil(-log10(eps));
            if (digits < 0) {
                digits = 0;
            }
            if (digits > DBL_DIG) {
                digits = DBL_DIG;
            }
        }
    }

    if (status == STATUS_OK) {
        status = sum_exp(x, eps, &value);
        if (status == STATUS_OK) {
            printf("Сумма а): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = sum_cos(x, eps, &value);
        if (status == STATUS_OK) {
            printf("Сумма б): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = sum_series_c(x, eps, &value);
        if (status == STATUS_OK) {
            printf("Сумма в): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = sum_series_d(x, eps, &value);
        if (status == STATUS_OK) {
            printf("Сумма г): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = integrate_simpson(integrand_a, 0.0, 1.0, eps, &value);
        if (status == STATUS_OK) {
            printf("Интеграл а): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = integrate_simpson(integrand_b, 0.0, 1.0, eps, &value);
        if (status == STATUS_OK) {
            printf("Интеграл б): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = integrate_simpson(integrand_c, 0.0, 1.0, eps, &value);
        if (status == STATUS_OK) {
            printf("Интеграл в): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        status = integrate_simpson(integrand_d, 0.0, 1.0, eps, &value);
        if (status == STATUS_OK) {
            printf("Интеграл г): %.*f\n", digits, value);
        }
    }

    if (status == STATUS_OK) {
        return 0;
    }

    switch (status) {
        case STATUS_ERR_ARGS:
            fprintf(stderr, "Ошибка: неверное количество аргументов командной строки. Запуск: %s <eps> <x>\n", argv[0]);
            break;

        case STATUS_ERR_INPUT:
            fprintf(stderr, "Ошибка: аргумент не является корректным вещественным числом.\n");
            break;

        case STATUS_ERR_RANGE:
            fprintf(stderr, "Ошибка: недопустимое значение (eps должен быть положительным и не меньше машинного эпсилон, x должен быть конечным).\n");
            break;

        case STATUS_ERR_DIVERGES:
            fprintf(stderr, "Ошибка: ряды в) и г) сходятся только при |x| < 1.\n");
            break;

        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Ошибка: переполнение или достигнут предел точности вычислений.\n");
            break;

        default:
            fprintf(stderr, "Ошибка: неизвестная ошибка.\n");
            break;
    }

    return 1;
}