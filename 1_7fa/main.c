#include "7lab1pac.h"
#include <stdlib.h>
#include <sys/stat.h>

static status_t is_same_file(const char *first, const char *second, int *same) {
    struct stat info_first;
    struct stat info_second;
    if (stat(first, &info_first) != 0) {
        return STATUS_ERR_FILE;
    }
    if (stat(second, &info_second) != 0) {
        *same = 0;
        return STATUS_OK;
    }
    *same = (info_first.st_dev == info_second.st_dev && info_first.st_ino == info_second.st_ino);
    return STATUS_OK;
}

static status_t run_merge(const char *path1, const char *path2, const char *path_out) {
    int same = 0;
    status_t status = is_same_file(path1, path_out, &same);
    if (status != STATUS_OK) {
        return status;
    }
    if (same) {
        return STATUS_ERR_SAME_FILE;
    }
    status = is_same_file(path2, path_out, &same);
    if (status != STATUS_OK) {
        return status;
    }
    if (same) {
        return STATUS_ERR_SAME_FILE;
    }
    FILE *in1 = fopen(path1, "r");
    if (in1 == NULL) {
        return STATUS_ERR_FILE;
    }
    FILE *in2 = fopen(path2, "r");
    if (in2 == NULL) {
        fclose(in1);
        return STATUS_ERR_FILE;
    }
    FILE *out = fopen(path_out, "w");
    if (out == NULL) {
        fclose(in1);
        fclose(in2);
        return STATUS_ERR_FILE;
    }
    status = merge_files(in1, in2, out);
    if (fclose(out) != 0 && status == STATUS_OK) {
        status = STATUS_ERR_FILE;
    }
    fclose(in1);
    fclose(in2);
    return status;
}

static status_t run_transform(const char *path_in, const char *path_out) {
    int same = 0;
    status_t status = is_same_file(path_in, path_out, &same);
    if (status != STATUS_OK) {
        return status;
    }
    if (same) {
        return STATUS_ERR_SAME_FILE;
    }
    FILE *in = fopen(path_in, "r");
    if (in == NULL) {
        return STATUS_ERR_FILE;
    }
    FILE *out = fopen(path_out, "w");
    if (out == NULL) {
        fclose(in);
        return STATUS_ERR_FILE;
    }
    status = transform_file(in, out);
    if (fclose(out) != 0 && status == STATUS_OK) {
        status = STATUS_ERR_FILE;
    }
    fclose(in);
    return status;
}

int main(int argc, char *argv[]) {
    status_t status = STATUS_OK;
    if (argc < 2) {
        status = STATUS_ERR_ARGS;
    } else if ((argv[1][0] != '-' && argv[1][0] != '/') || argv[1][1] == '\0' || argv[1][2] != '\0') {
        status = STATUS_ERR_FLAG;
    } else if (argv[1][1] == 'r') {
        status = (argc == 5) ? run_merge(argv[2], argv[3], argv[4]) : STATUS_ERR_ARGS;
    } else if (argv[1][1] == 'a') {
        status = (argc == 4) ? run_transform(argv[2], argv[3]) : STATUS_ERR_ARGS;
    } else {
        status = STATUS_ERR_FLAG;
    }
    switch (status) {
        case STATUS_OK:
            return 1;
        case STATUS_ERR_ARGS:
            fprintf(stderr, "Error: wrong number of arguments\n");
            break;
        case STATUS_ERR_FLAG:
            fprintf(stderr, "Error: unknown flag\n");
            break;
        case STATUS_ERR_FILE:
            fprintf(stderr, "Error: file operation failed\n");
            break;
        case STATUS_ERR_SAME_FILE:
            fprintf(stderr, "Error: input and output files are the same\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Error: memory allocation failed\n");
            break;
        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Error: overflow\n");
            break;
        default:
            fprintf(stderr, "Error: unknown error\n");
            break;
    }
    return 0;
}