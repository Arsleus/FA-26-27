#include "3lab3pac.h"
#include <stdio.h>

static status_t read_frequencies(const char *path, size_t *freq, size_t *total) {
    if (path == NULL || freq == NULL || total == NULL) {
        return STATUS_ERR_ARGS;
    }
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        return STATUS_ERR_FILE_OPEN;
    }
    status_t status = STATUS_OK;
    int ch = fgetc(file);
    while (ch != EOF) {
        status = add_byte(freq, total, (unsigned char)ch);
        if (status != STATUS_OK) {
            break;
        }
        ch = fgetc(file);
    }
    if (status == STATUS_OK && ferror(file)) {
        status = STATUS_ERR_FILE_READ;
    }
    fclose(file);
    return status;
}

static void print_table(FILE *out, const size_t *freq, const HuffCode *codes) {
    if (out == NULL || freq == NULL || codes == NULL) {
        return;
    }
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        if (codes[i].bits != NULL) {
            fprintf(out, "%zu %zu %s\n", i, freq[i], codes[i].bits);
        }
    }
}

static void print_stats(FILE *out, const HuffStats *stats) {
    if (out == NULL || stats == NULL) {
        return;
    }
    fprintf(out, "Original size: %zu bytes\n", stats->original_bytes);
    fprintf(out, "Encoded size: %zu bits\n", stats->encoded_bits);
    fprintf(out, "Encoded size: %zu bytes\n", stats->encoded_bytes);
    fprintf(out, "Saving: %.2f%%\n", stats->saving_percent);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: <program> <file>\n");
        return 1;
    }
    size_t freq[BYTE_VALUES] = {0};
    size_t total = 0;
    HuffTree tree = {NULL, 0, NO_NODE};
    HuffCode codes[BYTE_VALUES] = {{NULL, 0}};
    HuffStats stats = {0, 0, 0, 0.0};
    status_t status = read_frequencies(argv[1], freq, &total);
    if (status == STATUS_OK) {
        status = build_tree(freq, &tree);
    }
    if (status == STATUS_OK) {
        status = build_codes(&tree, codes);
    }
    if (status == STATUS_OK) {
        status = compute_stats(freq, codes, total, &stats);
    }
    if (status == STATUS_OK) {
        print_table(stdout, freq, codes);
        print_stats(stdout, &stats);
    }
    free_codes(codes);
    free_tree(&tree);
    switch (status) {
        case STATUS_OK:
            return 0;
        case STATUS_ERR_ARGS:
            fprintf(stderr, "Invalid arguments\n");
            break;
        case STATUS_ERR_FILE_OPEN:
            fprintf(stderr, "Cannot open file\n");
            break;
        case STATUS_ERR_FILE_READ:
            fprintf(stderr, "File read error\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Out of memory\n");
            break;
        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Counter overflow\n");
            break;
        case STATUS_ERR_EMPTY_HEAP:
            fprintf(stderr, "Internal error: empty heap\n");
            break;
        default:
            fprintf(stderr, "Unknown error\n");
            break;
    }
    return 1;
}