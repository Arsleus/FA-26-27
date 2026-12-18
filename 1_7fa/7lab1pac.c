#include "7lab1pac.h"
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>

status_t read_lexeme(FILE *in, char **lexeme) {
    int c = fgetc(in);
    while (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
        c = fgetc(in);
    }
    if (c == EOF) {
        *lexeme = NULL;
        return ferror(in) ? STATUS_ERR_FILE : STATUS_END;
    }
    char *buffer = NULL;
    size_t length = 0;
    while (c != EOF && c != ' ' && c != '\t' && c != '\n' && c != '\r') {
        if (length > SIZE_MAX - 2) {
            free(buffer);
            return STATUS_ERR_OVERFLOW;
        }
        char *tmp = (char *)realloc(buffer, length + 2);
        if (tmp == NULL) {
            free(buffer);
            return STATUS_ERR_MEMORY;
        }
        buffer = tmp;
        buffer[length] = (char)c;
        length++;
        c = fgetc(in);
    }
    if (ferror(in)) {
        free(buffer);
        return STATUS_ERR_FILE;
    }
    buffer[length] = '\0';
    *lexeme = buffer;
    return STATUS_OK;
}

status_t lexeme_to_ascii_base(const char *lexeme, unsigned int base, char **result) {
    size_t total = 0;
    for (size_t i = 0; lexeme[i] != '\0'; i++) {
        unsigned int value = (unsigned int)(unsigned char)lexeme[i];
        size_t digits = 1;
        for (value /= base; value > 0; value /= base) {
            digits++;
        }
        if (total > SIZE_MAX - digits - 1) {
            return STATUS_ERR_OVERFLOW;
        }
        total += digits;
    }
    char *buffer = (char *)malloc(total + 1);
    if (buffer == NULL) {
        return STATUS_ERR_MEMORY;
    }
    size_t position = 0;
    for (size_t i = 0; lexeme[i] != '\0'; i++) {
        unsigned int value = (unsigned int)(unsigned char)lexeme[i];
        size_t digits = 1;
        for (unsigned int rest = value / base; rest > 0; rest /= base) {
            digits++;
        }
        for (size_t j = digits; j > 0; j--) {
            buffer[position + j - 1] = (char)('0' + (value % base));
            value /= base;
        }
        position += digits;
    }
    buffer[position] = '\0';
    *result = buffer;
    return STATUS_OK;
}

status_t merge_files(FILE *in1, FILE *in2, FILE *out) {
    FILE *sources[2] = {in1, in2};
    int ended[2] = {0, 0};
    size_t turn = 0;
    int first = 1;
    while (!ended[0] || !ended[1]) {
        if (!ended[turn]) {
            char *lexeme = NULL;
            status_t status = read_lexeme(sources[turn], &lexeme);
            if (status == STATUS_END) {
                ended[turn] = 1;
            } else if (status != STATUS_OK) {
                return status;
            } else {
                int failed = (!first && fputc(' ', out) == EOF) || fputs(lexeme, out) == EOF;
                free(lexeme);
                if (failed) {
                    return STATUS_ERR_FILE;
                }
                first = 0;
            }
        }
        turn ^= 1;
    }
    return STATUS_OK;
}

status_t transform_file(FILE *in, FILE *out) {
    size_t index = 0;
    int first = 1;
    char *lexeme = NULL;
    status_t status = read_lexeme(in, &lexeme);
    while (status == STATUS_OK) {
        index++;
        char *converted = NULL;
        if (index % 2 == 0) {
            for (size_t i = 0; lexeme[i] != '\0'; i++) {
                lexeme[i] = (char)tolower((unsigned char)lexeme[i]);
            }
        }
        if (index % 10 == 0) {
            status = lexeme_to_ascii_base(lexeme, 4, &converted);
        } else if (index % 5 == 0) {
            status = lexeme_to_ascii_base(lexeme, 8, &converted);
        }
        if (status == STATUS_OK) {
            const char *text = (converted != NULL) ? converted : lexeme;
            if ((!first && fputc(' ', out) == EOF) || fputs(text, out) == EOF) {
                status = STATUS_ERR_FILE;
            }
            first = 0;
        }
        free(converted);
        free(lexeme);
        lexeme = NULL;
        if (status == STATUS_OK) {
            status = read_lexeme(in, &lexeme);
        }
    }
    return (status == STATUS_END) ? STATUS_OK : status;
}
