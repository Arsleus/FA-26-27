#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "6lab1pac.h"

#define POLYGON_EPS 1e-9
#define NUMBER_EPS 1e-9

static void print_status_message(status_t status) {
    switch (status) {
        case STATUS_OK:
            break;
        case STATUS_ERR_INVALID_ARG:
            fprintf(stderr, "Ошибка: некорректные аргументы\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Ошибка: недостаточно памяти\n");
            break;
        case STATUS_ERR_DEGENERATE:
            fprintf(stderr, "Ошибка: вырожденный многоугольник\n");
            break;
        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Ошибка: переполнение\n");
            break;
        case STATUS_ERR_FORMAT:
            fprintf(stderr, "Ошибка: неверный формат числа\n");
            break;
        case STATUS_ERR_NO_ROOT:
            fprintf(stderr, "Ошибка: на отрезке нет корня\n");
            break;
        default:
            fprintf(stderr, "Ошибка: неизвестный код %d\n", (int)status);
            break;
    }
}

static void print_polygon_case(const char *name, status_t status, int is_convex) {
    if (status != STATUS_OK) {
        fprintf(stderr, "%s: ", name);
        print_status_message(status);
        return;
    }
    printf("%s: %s\n", name, is_convex ? "выпуклый" : "невыпуклый");
}

static void print_double_case(const char *name, status_t status, double value) {
    if (status != STATUS_OK) {
        fprintf(stderr, "%s: ", name);
        print_status_message(status);
        return;
    }
    printf("%s: %.10g\n", name, value);
}

static void print_kaprekar_case(const char *title, status_t status, const char **found, size_t found_count) {
    if (status != STATUS_OK) {
        fprintf(stderr, "%s: ", title);
        print_status_message(status);
        return;
    }
    printf("%s:", title);
    if (found_count == 0) {
        printf(" нет");
    }
    for (size_t i = 0; i < found_count; i++) {
        printf(" %s", found[i]);
    }
    printf("\n");
}

static void show_polygon(void) {
    int is_convex = 0;
    status_t status = polygon_is_convex(&is_convex, POLYGON_EPS, 4, 0.0, 0.0, 1.0, 0.0, 1.0, 1.0, 0.0, 1.0);
    print_polygon_case("квадрат", status, is_convex);
    status = polygon_is_convex(&is_convex, POLYGON_EPS, 4, 0.0, 0.0, 2.0, 1.0, 4.0, 0.0, 2.0, 4.0);
    print_polygon_case("стрелка", status, is_convex);
}

static void show_polynomial(void) {
    double value = 0.0;
    status_t status = polynomial_value(&value, 2.0, 2, 2.0, -3.0, 1.0);
    print_double_case("2x^2 - 3x + 1 при x = 2", status, value);
    status = polynomial_value(&value, -2.0, 3, 1.0, 0.0, -1.0, 4.0);
    print_double_case("x^3 - x + 4 при x = -2", status, value);
}

static status_t show_kaprekar(void) {
    const char **found = NULL;
    size_t found_count = 0;
    status_t status = find_kaprekar_numbers(&found, &found_count, 10, 6, "1", "9", "45", "55", "297", "12");
    print_kaprekar_case("основание 10", status, found, found_count);
    free(found);
    found = NULL;
    found_count = 0;
    if (status == STATUS_ERR_MEMORY) {
        return status;
    }
    status = find_kaprekar_numbers(&found, &found_count, 2, 4, "1", "10", "110", "111");
    print_kaprekar_case("основание 2", status, found, found_count);
    free(found);
    found = NULL;
    found_count = 0;
    if (status == STATUS_ERR_MEMORY) {
        return status;
    }
    return status == STATUS_ERR_MEMORY ? status : STATUS_OK;
}

static void show_geometric_mean(void) {
    double value = 0.0;
    status_t status = geometric_mean(&value, NUMBER_EPS, 2, 2.0, 8.0);
    print_double_case("среднее геометрическое 2 и 8", status, value);
    status = geometric_mean(&value, NUMBER_EPS, 3, 1.0, 4.0, 5.0);
    print_double_case("среднее геометрическое 1, 4 и 5", status, value);
}

static void show_power(void) {
    double value = 0.0;
    status_t status = power_integer(2.0, 10, NUMBER_EPS, &value);
    print_double_case("2^10", status, value);
    status = power_integer(2.0, -3, NUMBER_EPS, &value);
    print_double_case("2^-3", status, value);
    status = power_integer(-2.0, 3, NUMBER_EPS, &value);
    print_double_case("(-2)^3", status, value);
}

static double equation_square(double x) {
    return x * x - 2.0;
}

static double equation_cubic(double x) {
    return x * x * x - x - 2.0;
}

static double equation_cosine(double x) {
    return cos(x) - x;
}

static void show_bisection(void) {
    double root = 0.0;
    status_t status = bisection_root(1.0, 2.0, 1e-3, equation_square, &root);
    print_double_case("x^2 - 2 на [1; 2], eps 1e-3", status, root);
    status = bisection_root(1.0, 2.0, 1e-6, equation_cubic, &root);
    print_double_case("x^3 - x - 2 на [1; 2], eps 1e-6", status, root);
    status = bisection_root(0.0, 1.0, 1e-6, equation_cosine, &root);
    print_double_case("cos x - x на [0; 1], eps 1e-6", status, root);
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        fprintf(stderr, "Ошибка: программа не принимает аргументов\n");
        fprintf(stderr, "%s\n", argv[0]);
        return 1;
    }
    printf("1\n");
    show_polygon();
    printf("\n2\n");
    show_polynomial();
    printf("\n3\n");
    status_t status = show_kaprekar();
    if (status != STATUS_OK) {
        return 1;
    }
    printf("\n4\n");
    show_geometric_mean();
    printf("\n5\n");
    show_power();
    printf("\n6\n");
    show_bisection();
    return 0;
}