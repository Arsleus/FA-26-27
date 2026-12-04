#include "4lab1pac.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int is_digit_char(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

static int is_latin_letter(char symbol) {
    return (symbol >= 'a' && symbol <= 'z') ||
           (symbol >= 'A' && symbol <= 'Z');
}

static int is_space_char(char symbol) {
    return symbol == ' ' || symbol == '\t';
}

static status_t write_hex_code(char symbol, FILE *output_stream) {
    unsigned char value = (unsigned char)symbol;
    unsigned int high = (unsigned int)(value >> 4);
    unsigned int low = (unsigned int)(value & 0x0F);
    char high_char;
    char low_char;

    if (high < 10) {
        high_char = (char)('0' + high);
    } else {
        high_char = (char)('A' + (high - 10));
    }

    if (low < 10) {
        low_char = (char)('0' + low);
    } else {
        low_char = (char)('A' + (low - 10));
    }

    if (fputc(high_char, output_stream) == EOF) {
        return STATUS_ERR_FILE_WRITE;
    }

    if (fputc(low_char, output_stream) == EOF) {
        return STATUS_ERR_FILE_WRITE;
    }

    return STATUS_OK;
}

status_t process_stream(FILE *input_stream, FILE *output_stream, char mode) {
    if (input_stream == NULL || output_stream == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (mode != 'd' && mode != 'i' && mode != 's' && mode != 'a') {
        return STATUS_ERR_INVALID_DATA;
    }

    int symbol = fgetc(input_stream);
    int latin_count = 0;
    int other_count = 0;
    int line_is_open = 0;
    int hex_is_first = 1;

    while (symbol != EOF) {
        char current = (char)symbol;

        if (mode == 'd') {
            if (!is_digit_char(current)) {
                if (fputc(current, output_stream) == EOF) {
                    return STATUS_ERR_FILE_WRITE;
                }
            }
        } else if (mode == 'a') {
            if (!hex_is_first) {
                if (fputc(' ', output_stream) == EOF) {
                    return STATUS_ERR_FILE_WRITE;
                }
            }

            if (is_digit_char(current)) {
                if (fputc(current, output_stream) == EOF) {
                    return STATUS_ERR_FILE_WRITE;
                }
            } else {
                status_t status = write_hex_code(current, output_stream);


                if (status != STATUS_OK) {
                    return status;
                }
            }

            hex_is_first = 0;
        } else {
            if (current == '\r') {
                line_is_open = 1;
            } else if (current == '\n') {
                int count = (mode == 'i') ? latin_count : other_count;

                if (fprintf(output_stream, "%d\n", count) < 0) {
                    return STATUS_ERR_FILE_WRITE;
                }

                latin_count = 0;
                other_count = 0;
                line_is_open = 0;
            } else {
                line_is_open = 1;

                if (is_latin_letter(current)) {
                    latin_count++;
                } else if (!is_digit_char(current) && !is_space_char(current)) {
                    other_count++;
                }
            }
        }

        symbol = fgetc(input_stream);
    }

    if (ferror(input_stream)) {
        return STATUS_ERR_FILE_READ;
    }

    if ((mode == 'i' || mode == 's') && line_is_open) {
        int count = (mode == 'i') ? latin_count : other_count;

        if (fprintf(output_stream, "%d\n", count) < 0) {
            return STATUS_ERR_FILE_WRITE;
        }
    }

    return STATUS_OK;
}

status_t build_output_path(const char *input_path, const char *output_path, char **out_path) {
    if (input_path == NULL || out_path == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_path = NULL;

    if (output_path != NULL) {
        size_t length = strlen(output_path);

        if (length > SIZE_MAX - 1) {
            return STATUS_ERR_OVERFLOW;
        }

        char *copy = (char *)malloc((length + 1) * sizeof(char));

        if (copy == NULL) {
            return STATUS_ERR_MEMORY;
        }

        memcpy(copy, output_path, length + 1);
        *out_path = copy;

        return STATUS_OK;
    }

    size_t prefix_length = strlen("out_");
    size_t input_length = strlen(input_path);

    if (input_length > SIZE_MAX - prefix_length - 1) {
        return STATUS_ERR_OVERFLOW;
    }

    size_t total_length = prefix_length + input_length;
    char *result = (char *)malloc((total_length + 1) * sizeof(char));

    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }

    memcpy(result, "out_", prefix_length);
    memcpy(result + prefix_length, input_path, input_length + 1);
    *out_path = result;

    return STATUS_OK;
}

void free_path(char *path) {
    free(path);
}

