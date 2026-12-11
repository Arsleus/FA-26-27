#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include "10lab1pac.h"

#define MIN_BASE 2
#define MAX_BASE 36
#define DECIMAL_BASE 10

status_t read_base(int *out_base) {
    int base = 0;
    int c = 0;
    int has_digits = 0;

    if (out_base == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_base = 0;

    while ((c = getchar()) != EOF && c != ' ' && c != '\t' && c != '\n' && c != '\r') {
        if (c < '0' || c > '9') {
            return STATUS_ERR_INVALID_DATA;
        }

        if (base > (INT_MAX - (c - '0')) / 10) {
            return STATUS_ERR_OVERFLOW;
        }

        base = base * 10 + (c - '0');
        has_digits = 1;
    }

    if (!has_digits) {
        return STATUS_ERR_NO_INPUT;
    }

    if (base < MIN_BASE || base > MAX_BASE) {
        return STATUS_ERR_INVALID_DATA;
    }

    *out_base = base;

    return STATUS_OK;
}

static int is_valid_digit(char c, int base) {
    int value;

    if (c >= '0' && c <= '9') {
        value = c - '0';
    } else if (c >= 'A' && c <= 'Z') {
        value = c - 'A' + 10;
    } else {
        return 0;
    }

    return value < base;
}

static int digit_value(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }

    return c - 'A' + 10;
}

status_t read_token(char **out_token) {
    size_t length = 0;
    char *token = NULL;
    char *new_token = NULL;
    int c = 0;

    if (out_token == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_token = NULL;

    do {
        c = getchar();

        if (c == EOF) {
            return STATUS_ERR_NO_INPUT;
        }
    } while (c == ' ' || c == '\t' || c == '\n' || c == '\r');

    do {
        if (length > SIZE_MAX - 2) {
            free(token);
            return STATUS_ERR_OVERFLOW;
        }

        new_token = (char *)realloc(token, length + 1);

        if (new_token == NULL) {
            free(token);
            return STATUS_ERR_MEMORY;
        }

        token = new_token;
        token[length] = (char)c;
        length++;

        c = getchar();
    } while (c != EOF && c != ' ' && c != '\t' && c != '\n' && c != '\r');

    new_token = (char *)realloc(token, length + 1);

    if (new_token == NULL) {
        free(token);
        return STATUS_ERR_MEMORY;
    }

    new_token[length] = '\0';
    *out_token = new_token;

    return STATUS_OK;
}

int is_stop(const char *text) {
    return text != NULL && strcmp(text, "Stop") == 0;
}

static size_t skip_sign_and_zeros(const char *number) {
    size_t index = 0;

    if (number[index] == '-') {
        index++;
    }

    while (number[index] == '0') {
        index++;
    }

    return index;
}

status_t abs_compare_base(const char *left, const char *right, int *out_comparison) {
    size_t left_start;
    size_t right_start;
    size_t left_length = 0;
    size_t right_length = 0;
    size_t i;

    if (left == NULL || right == NULL || out_comparison == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    left_start = skip_sign_and_zeros(left);
    right_start = skip_sign_and_zeros(right);

    while (left[left_start + left_length] != '\0') {
        left_length++;
    }

    while (right[right_start + right_length] != '\0') {
        right_length++;
    }

    if (left_length != right_length) {
        *out_comparison = left_length > right_length ? 1 : -1;
        return STATUS_OK;
    }

    for (i = 0; i < left_length; i++) {
        int left_value = digit_value(left[left_start + i]);
        int right_value = digit_value(right[right_start + i]);

        if (left_value != right_value) {
            *out_comparison = left_value > right_value ? 1 : -1;
            return STATUS_OK;
        }
    }

    *out_comparison = 0;
    return STATUS_OK;
}

static status_t normalize_result(char **result) {
    size_t start = 0;
    size_t length = 0;
    char *shrunk;

    if (result == NULL || *result == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if ((*result)[0] == '\0') {
        shrunk = (char *)realloc(*result, 2);

        if (shrunk == NULL) {
            return STATUS_ERR_MEMORY;
        }

        shrunk[0] = '0';
        shrunk[1] = '\0';
        *result = shrunk;

        return STATUS_OK;
    }

    while ((*result)[start] == '0' && (*result)[start + 1] != '\0') {
        start++;
    }

    if (start == 0) {
        return STATUS_OK;
    }

    while ((*result)[start + length] != '\0') {
        (*result)[length] = (*result)[start + length];
        length++;
    }

    (*result)[length] = '\0';

    shrunk = (char *)realloc(*result, length + 1);

    if (shrunk == NULL) {
        return STATUS_ERR_MEMORY;
    }

    *result = shrunk;

    return STATUS_OK;
}

static char digit_to_char(int value) {
    if (value < DECIMAL_BASE) {
        return (char)('0' + value);
    }

    return (char)('A' + value - DECIMAL_BASE);
}

static status_t reverse_string(char *text) {
    size_t length = 0;
    size_t left_index;
    size_t right_index;

    if (text == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    while (text[length] != '\0') {
        length++;
    }

    if (length < 2) {
        return STATUS_OK;
    }

    left_index = 0;
    right_index = length - 1;

    while (left_index < right_index) {
        char temp = text[left_index];
        text[left_index] = text[right_index];
        text[right_index] = temp;
        left_index++;
        right_index--;
    }

    return STATUS_OK;
}

static status_t add_magnitudes(const char *left, const char *right, int base, char **out_result) {
    size_t left_length = 0;
    size_t right_length = 0;
    size_t max_length;
    size_t i;
    size_t j;
    size_t k = 0;
    int carry = 0;
    char *result;
    status_t status;

    if (left == NULL || right == NULL || out_result == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    while (left[left_length] != '\0') {
        left_length++;
    }

    while (right[right_length] != '\0') {
        right_length++;
    }

    max_length = left_length > right_length ? left_length : right_length;

    if (max_length > SIZE_MAX - 2) {
        return STATUS_ERR_OVERFLOW;
    }

    result = (char *)malloc(max_length + 2);

    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }

    i = left_length;
    j = right_length;

    while (i > 0 || j > 0 || carry > 0) {
        int sum = carry;

        if (i > 0) {
            sum += digit_value(left[i - 1]);
            i--;
        }

        if (j > 0) {
            sum += digit_value(right[j - 1]);
            j--;
        }

        result[k] = digit_to_char(sum % base);
        k++;

        carry = sum / base;
    }

    result[k] = '\0';

    status = reverse_string(result);

    if (status != STATUS_OK) {
        free(result);
        return status;
    }

    status = normalize_result(&result);

    if (status != STATUS_OK) {
        free(result);
        return status;
    }

    *out_result = result;

    return STATUS_OK;
}

static status_t subtract_magnitudes(const char *bigger, const char *smaller, int base, char **out_result) {
    size_t bigger_length = 0;
    size_t smaller_length = 0;
    size_t i;
    size_t j;
    size_t k = 0;
    int borrow = 0;
    char *result;
    status_t status;

    if (bigger == NULL || smaller == NULL || out_result == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    while (bigger[bigger_length] != '\0') {
        bigger_length++;
    }

    while (smaller[smaller_length] != '\0') {
        smaller_length++;
    }

    if (bigger_length > SIZE_MAX - 1) {
        return STATUS_ERR_OVERFLOW;
    }

    result = (char *)malloc(bigger_length + 1);

    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }

    i = bigger_length;
    j = smaller_length;

    while (i > 0) {
        int bigger_value = digit_value(bigger[i - 1]);
        int smaller_value = 0;
        int difference;

        if (j > 0) {
            smaller_value = digit_value(smaller[j - 1]);
            j--;
        }

        difference = bigger_value - smaller_value - borrow;

        if (difference < 0) {
            difference += base;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result[k] = digit_to_char(difference);
        k++;
        i--;
    }

    result[k] = '\0';

    status = reverse_string(result);

    if (status != STATUS_OK) {
        free(result);
        return status;
    }

    status = normalize_result(&result);

    if (status != STATUS_OK) {
        free(result);
        return status;
    }

    *out_result = result;

    return STATUS_OK;
}

static status_t prepend_minus(char **number) {
    size_t length = 0;
    char *grown;

    if (number == NULL || *number == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    while ((*number)[length] != '\0') {
        length++;
    }

    if (length > SIZE_MAX - 2) {
        return STATUS_ERR_OVERFLOW;
    }

    grown = (char *)realloc(*number, length + 2);

    if (grown == NULL) {
        return STATUS_ERR_MEMORY;
    }

    for (size_t i = length + 1; i > 0; i--) {
        grown[i] = grown[i - 1];
    }

    grown[0] = '-';
    *number = grown;

    return STATUS_OK;
}

static status_t append_char(char **buffer, size_t *length, char c) {
    char *grown;

    if (buffer == NULL || length == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (*length > SIZE_MAX - 2) {
        return STATUS_ERR_OVERFLOW;
    }

    grown = (char *)realloc(*buffer, *length + 2);

    if (grown == NULL) {
        return STATUS_ERR_MEMORY;
    }

    grown[*length] = c;
    grown[*length + 1] = '\0';
    *buffer = grown;
    (*length)++;

    return STATUS_OK;
}

status_t validate_number(const char *number, int base) {
    size_t start = 0;
    size_t i;

    if (number == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (number[start] == '-') {
        start++;
    }

    if (number[start] == '\0') {
        return STATUS_ERR_INVALID_DATA;
    }

    for (i = start; number[i] != '\0'; i++) {
        if (!is_valid_digit(number[i], base)) {
            return STATUS_ERR_INVALID_DATA;
        }
    }

    return STATUS_OK;
}

status_t add_base(const char *left, const char *right, int base, char **out_result) {
    const char *left_digits;
    const char *right_digits;
    int left_negative;
    int right_negative;
    int negative;
    int comparison = 0;
    char *result = NULL;
    status_t status;

    if (left == NULL || right == NULL || out_result == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_result = NULL;

    if (base < MIN_BASE || base > MAX_BASE) {
        return STATUS_ERR_INVALID_DATA;
    }

    left_negative = left[0] == '-';
    right_negative = right[0] == '-';
    left_digits = left + skip_sign_and_zeros(left);
    right_digits = right + skip_sign_and_zeros(right);

    if (left_negative == right_negative) {
        negative = left_negative;
        status = add_magnitudes(left_digits, right_digits, base, &result);
    } else {
        status = abs_compare_base(left, right, &comparison);

        if (status != STATUS_OK) {
            return status;
        }

        if (comparison >= 0) {
            negative = left_negative;
            status = subtract_magnitudes(left_digits, right_digits, base, &result);
        } else {
            negative = right_negative;
            status = subtract_magnitudes(right_digits, left_digits, base, &result);
        }
    }

    if (status != STATUS_OK) {
        return status;
    }

    if (negative && result[0] != '0') {
        status = prepend_minus(&result);

        if (status != STATUS_OK) {
            free(result);
            return status;
        }
    }

    *out_result = result;

    return STATUS_OK;
}

status_t normalize_number(const char *number, char **out_result) {
    size_t start;
    size_t length = 0;
    size_t digits;
    size_t offset = 0;
    size_t i;
    int negative;
    char *result;

    if (number == NULL || out_result == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_result = NULL;

    start = skip_sign_and_zeros(number);

    while (number[start + length] != '\0') {
        length++;
    }

    negative = number[0] == '-' && length > 0;
    digits = length > 0 ? length : 1;

    if (digits > SIZE_MAX - 2) {
        return STATUS_ERR_OVERFLOW;
    }

    result = (char *)malloc(digits + (negative ? 1 : 0) + 1);

    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }

    if (negative) {
        result[offset] = '-';
        offset++;
    }

    if (length == 0) {
        result[offset] = '0';
        offset++;
    } else {
        for (i = 0; i < length; i++) {
            result[offset + i] = number[start + i];
        }

        offset += length;
    }

    result[offset] = '\0';
    *out_result = result;

    return STATUS_OK;
}

static status_t divide_digits(int *digits, size_t count, size_t *first, int source_base, int target_base, int *out_remainder) {
    int remainder = 0;
    size_t i;

    if (digits == NULL || first == NULL || out_remainder == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (*first > count) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (source_base < MIN_BASE || source_base > MAX_BASE || target_base < MIN_BASE || target_base > MAX_BASE) {
        return STATUS_ERR_INVALID_DATA;
    }

    for (i = *first; i < count; i++) {
        int current = remainder * source_base + digits[i];

        digits[i] = current / target_base;
        remainder = current % target_base;
    }

    while (*first < count && digits[*first] == 0) {
        (*first)++;
    }

    *out_remainder = remainder;

    return STATUS_OK;
}

static status_t parse_digits(const char *number, size_t start, size_t *out_count, int **out_digits) {
    size_t count = 0;
    size_t i;
    int *digits;

    if (number == NULL || out_count == NULL || out_digits == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_count = 0;
    *out_digits = NULL;

    while (number[start + count] != '\0') {
        count++;
    }

    if (count == 0) {
        return STATUS_OK;
    }

    if (count > SIZE_MAX / sizeof(int)) {
        return STATUS_ERR_OVERFLOW;
    }

    digits = (int *)malloc(count * sizeof(int));

    if (digits == NULL) {
        return STATUS_ERR_MEMORY;
    }

    for (i = 0; i < count; i++) {
        digits[i] = digit_value(number[start + i]);
    }

    *out_count = count;
    *out_digits = digits;

    return STATUS_OK;
}

status_t convert_base(const char *number, int source_base, int target_base, char **out_result) {
    size_t count = 0;
    size_t first = 0;
    size_t length = 0;
    int negative;
    int remainder = 0;
    int *digits = NULL;
    char *result = NULL;
    status_t status;

    if (number == NULL || out_result == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_result = NULL;

    if (source_base < MIN_BASE || source_base > MAX_BASE || target_base < MIN_BASE || target_base > MAX_BASE) {
        return STATUS_ERR_INVALID_DATA;
    }

    negative = number[0] == '-';

    status = parse_digits(number, skip_sign_and_zeros(number), &count, &digits);

    if (status != STATUS_OK) {
        return status;
    }

    if (count == 0) {
        status = append_char(&result, &length, '0');
    } else {
        while (status == STATUS_OK && first < count) {
            status = divide_digits(digits, count, &first, source_base, target_base, &remainder);

            if (status == STATUS_OK) {
                status = append_char(&result, &length, digit_to_char(remainder));
            }
        }

        if (status == STATUS_OK && negative) {
            status = append_char(&result, &length, '-');
        }
    }

    if (status == STATUS_OK) {
        status = reverse_string(result);
    }

    free(digits);

    if (status != STATUS_OK) {
        free(result);
        return status;
    }

    *out_result = result;

    return STATUS_OK;
}