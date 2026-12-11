#include <stdio.h>
#include <stdlib.h>
#include "10lab1pac.h"

static status_t print_converted_pair(const char *maximum, const char *sum, int source_base, int target_base) {
    char *maximum_text = NULL;
    char *sum_text = NULL;
    status_t status;

    if (maximum == NULL || sum == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    status = convert_base(maximum, source_base, target_base, &maximum_text);

    if (status != STATUS_OK) {
        return status;
    }

    status = convert_base(sum, source_base, target_base, &sum_text);

    if (status != STATUS_OK) {
        free(maximum_text);
        return status;
    }

    printf("%s %s\n", maximum_text, sum_text);

    free(maximum_text);
    free(sum_text);

    return STATUS_OK;
}

static void print_error(status_t status) {
    switch (status) {
        case STATUS_OK:
            break;
        case STATUS_ERR_NULL_ARG:
            fprintf(stderr, "Error: null argument\n");
            break;
        case STATUS_ERR_INVALID_DATA:
            fprintf(stderr, "Error: invalid input data\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Error: memory allocation failed\n");
            break;
        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Error: size overflow\n");
            break;
        case STATUS_ERR_NO_INPUT:
            fprintf(stderr, "Error: not enough input\n");
            break;
        default:
            fprintf(stderr, "Error: unknown error\n");
            break;
    }
}

static status_t update_state(const char *token, int base, char **maximum, char **sum) {
    char *new_maximum = NULL;
    char *new_sum = NULL;
    int comparison = 0;
    status_t status;

    if (token == NULL || maximum == NULL || sum == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (*maximum == NULL) {
        status = normalize_number(token, &new_maximum);

        if (status != STATUS_OK) {
            return status;
        }

        status = normalize_number(token, &new_sum);

        if (status != STATUS_OK) {
            free(new_maximum);
            return status;
        }

        *maximum = new_maximum;
        *sum = new_sum;

        return STATUS_OK;
    }

    status = add_base(*sum, token, base, &new_sum);

    if (status != STATUS_OK) {
        return status;
    }

    status = abs_compare_base(token, *maximum, &comparison);

    if (status != STATUS_OK) {
        free(new_sum);
        return status;
    }

    if (comparison > 0) {
        status = normalize_number(token, &new_maximum);

        if (status != STATUS_OK) {
            free(new_sum);
            return status;
        }

        free(*maximum);
        *maximum = new_maximum;
    }

    free(*sum);
    *sum = new_sum;

    return STATUS_OK;
}

static status_t read_numbers(int base, char **out_maximum, char **out_sum) {
    char *token = NULL;
    char *maximum = NULL;
    char *sum = NULL;
    int stopped = 0;
    status_t status = STATUS_OK;

    if (out_maximum == NULL || out_sum == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_maximum = NULL;
    *out_sum = NULL;

    while (status == STATUS_OK && !stopped) {
        status = read_token(&token);

        if (status == STATUS_OK) {
            if (is_stop(token)) {
                stopped = 1;
            } else {
                status = validate_number(token, base);

                if (status == STATUS_OK) {
                    status = update_state(token, base, &maximum, &sum);
                }
            }

            free(token);
            token = NULL;
        }
    }

    if (status == STATUS_OK && maximum == NULL) {
        status = STATUS_ERR_NO_INPUT;
    }

    if (status != STATUS_OK) {
        free(maximum);
        free(sum);
        return status;
    }

    *out_maximum = maximum;
    *out_sum = sum;

    return STATUS_OK;
}

int main(int argc, char *argv[]) {
    const int target_bases[] = {9, 18, 27, 36};
    size_t target_count = sizeof(target_bases) / sizeof(target_bases[0]);
    size_t i;
    int base = 0;
    char *maximum = NULL;
    char *sum = NULL;
    status_t status;

    (void)argv;

    if (argc != 1) {
        print_error(STATUS_ERR_INVALID_DATA);
        return (int)STATUS_ERR_INVALID_DATA;
    }

    status = read_base(&base);

    if (status != STATUS_OK) {
        print_error(status);
        return (int)status;
    }

    status = read_numbers(base, &maximum, &sum);

    if (status != STATUS_OK) {
        print_error(status);
        return (int)status;
    }

    printf("%s %s\n", maximum, sum);

    for (i = 0; i < target_count && status == STATUS_OK; i++) {
        status = print_converted_pair(maximum, sum, base, target_bases[i]);
    }

    free(maximum);
    free(sum);

    if (status != STATUS_OK) {
        print_error(status);
        return (int)status;
    }

    return 0;
}