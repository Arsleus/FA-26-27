#include <math.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "7lab2pac.h"

#define ARG_COUNT 2
#define DEMO_VECTORS ((size_t)3)
#define NORM_COUNT ((size_t)3)
#define EPS 1e-9

static status_t read_double(FILE *file, double *value) {
    if (file == NULL || value == NULL) {
        return STATUS_ERR_INVALID_ARG;
    }
    int c = fgetc(file);
    while (isspace(c)) {
        c = fgetc(file);
    }
    if (c == EOF) {
        return STATUS_ERR_FORMAT;
    }
    char *token = NULL;
    size_t len = 0;
    while (c != EOF && !isspace(c)) {
        if (!isdigit(c) && c != '+' && c != '-' && c != '.' && c != 'e' && c != 'E') {
            free(token);
            return STATUS_ERR_FORMAT;
        }
        if (len > SIZE_MAX - 2) {
            free(token);
            return STATUS_ERR_MEMORY;
        }
        char *tmp = (char *)realloc(token, len + 2);
        if (tmp == NULL) {
            free(token);
            return STATUS_ERR_MEMORY;
        }
        token = tmp;
        token[len] = (char)c;
        len++;
        c = fgetc(file);
    }
    if (c != EOF) {
        ungetc(c, file);
    }
    token[len] = '\0';
    char *end = NULL;
    double parsed = strtod(token, &end);
    if (end == token || *end != '\0' || !isfinite(parsed)) {
        free(token);
        return STATUS_ERR_FORMAT;
    }
    free(token);
    *value = parsed;
    return STATUS_OK;
}

static status_t read_size(FILE *file, size_t *value) {
    if (file == NULL || value == NULL) {
        return STATUS_ERR_INVALID_ARG;
    }
    int c = fgetc(file);
    while (isspace(c)) {
        c = fgetc(file);
    }
    if (!isdigit(c)) {
        return STATUS_ERR_FORMAT;
    }
    size_t result = 0;
    while (isdigit(c)) {
        size_t digit = (size_t)(c - '0');
        if (result > (SIZE_MAX - digit) / 10) {
            return STATUS_ERR_FORMAT;
        }
        result = result * 10 + digit;
        c = fgetc(file);
    }
    if (c != EOF) {
        ungetc(c, file);
    }
    *value = result;
    return STATUS_OK;
}

static void free_vectors(Vector *vectors, size_t m) {
    if (vectors == NULL) {
        return;
    }
    for (size_t i = 0; i < m; i++) {
        free(vectors[i].coords);
    }
    free(vectors);
}

static status_t read_vectors(FILE *file, size_t n, size_t m, Vector **vectors) {
    if (file == NULL || vectors == NULL || n == 0 || m == 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (m > SIZE_MAX / sizeof(Vector) || n > SIZE_MAX / sizeof(double)) {
        return STATUS_ERR_MEMORY;
    }
    Vector *result = (Vector *)calloc(m, sizeof(Vector));
    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }
    for (size_t i = 0; i < m; i++) {
        result[i].coords = (double *)malloc(n * sizeof(double));
        if (result[i].coords == NULL) {
            free_vectors(result, m);
            return STATUS_ERR_MEMORY;
        }
        for (size_t j = 0; j < n; j++) {
            status_t status = read_double(file, &result[i].coords[j]);
            if (status != STATUS_OK) {
                free_vectors(result, m);
                return status;
            }
        }
    }
    *vectors = result;
    return STATUS_OK;
}

static status_t read_matrix(FILE *file, size_t n, double **matrix) {
    if (file == NULL || matrix == NULL || n == 0) {
        return STATUS_ERR_INVALID_ARG;
    }
    if (n > SIZE_MAX / n) {
        return STATUS_ERR_MEMORY;
    }
    size_t count = n * n;
    if (count > SIZE_MAX / sizeof(double)) {
        return STATUS_ERR_MEMORY;
    }
    double *result = (double *)malloc(count * sizeof(double));
    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }
    for (size_t i = 0; i < count; i++) {
        status_t status = read_double(file, &result[i]);
        if (status != STATUS_OK) {
            free(result);
            return status;
        }
    }
    *matrix = result;
    return STATUS_OK;
}

static status_t read_p(FILE *file, double eps, double *p) {
    if (file == NULL || p == NULL) {
        return STATUS_ERR_INVALID_ARG;
    }
    double value = 0.0;
    status_t status = read_double(file, &value);
    if (status != STATUS_OK) {
        return status;
    }
    if (value < 1.0 - eps) {
        return STATUS_ERR_FORMAT;
    }
    *p = value;
    return STATUS_OK;
}

static status_t print_results(FILE *out, const NormResult *results, size_t k, const char *const *names) {
    if (out == NULL || results == NULL || names == NULL) {
        return STATUS_ERR_INVALID_ARG;
    }
    for (size_t t = 0; t < k; t++) {
        if (fprintf(out, "%s:", names[t]) < 0) {
            return STATUS_ERR_FILE;
        }
        for (size_t i = 0; i < results[t].count; i++) {
            if (fprintf(out, " %zu", results[t].indices[i] + 1) < 0) {
                return STATUS_ERR_FILE;
            }
        }
        if (fprintf(out, "\n") < 0) {
            return STATUS_ERR_FILE;
        }
    }
    return STATUS_OK;
}

int main(int argc, char **argv) {
    if (argc != ARG_COUNT) {
        fprintf(stderr, "Usage: program <input_file>\n");
        return EXIT_FAILURE;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open input file\n");
        return EXIT_FAILURE;
    }
    const char *const names[NORM_COUNT] = {"inf", "p", "A"};
    size_t n = 0;
    Vector *vecs = NULL;
    double *matrix = NULL;
    NormResult *results = NULL;
    PNormParams pp;
    pp.p = 0.0;
    pp.eps = EPS;
    ANormParams ap;
    ap.matrix = NULL;
    ap.eps = EPS;
    status_t status = read_size(file, &n);
    if (status == STATUS_OK && n == 0) {
        status = STATUS_ERR_FORMAT;
    }
    if (status == STATUS_OK) {
        status = read_vectors(file, n, DEMO_VECTORS, &vecs);
    }
    if (status == STATUS_OK) {
        status = read_p(file, EPS, &pp.p);
    }
    if (status == STATUS_OK) {
        status = read_matrix(file, n, &matrix);
    }
    fclose(file);
    if (status == STATUS_OK) {
        ap.matrix = matrix;
        status = find_longest_vectors(n, DEMO_VECTORS, NORM_COUNT, EPS, &results,
                                      vecs[0], vecs[1], vecs[2],
                                      (GenericFunc)norm_inf, (const void *)NULL,
                                      (GenericFunc)norm_p, (const void *)&pp,
                                      (GenericFunc)norm_a, (const void *)&ap);
    }
    if (status == STATUS_OK) {
        status = print_results(stdout, results, NORM_COUNT, names);
    }
    free_results(results, NORM_COUNT);
    free(matrix);
    free_vectors(vecs, DEMO_VECTORS);
    switch (status) {
        case STATUS_OK:
            return EXIT_SUCCESS;
        case STATUS_ERR_INVALID_ARG:
            fprintf(stderr, "Error: invalid argument\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Error: memory allocation failed\n");
            break;
        case STATUS_ERR_FILE:
            fprintf(stderr, "Error: output failed\n");
            break;
        case STATUS_ERR_FORMAT:
            fprintf(stderr, "Error: invalid input format\n");
            break;
    }
    return EXIT_FAILURE;
}