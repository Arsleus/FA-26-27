#include "4lab1pac.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    status_t status = STATUS_OK;
    char mode = '\0';
    int explicit_output = 0;
    const char *input_path = NULL;
    const char *explicit_output_path = NULL;
    char *output_path = NULL;
    FILE *input_stream = NULL;
    FILE *output_stream = NULL;

    if (argc < 3 || argc > 4) {
        status = STATUS_ERR_ARGC;
    } else {
        const char *flag = argv[1];
        input_path = argv[2];

        if (flag[0] != '-' && flag[0] != '/') {
            status = STATUS_ERR_INVALID_DATA;
        } else if (flag[1] == 'n') {
            explicit_output = 1;

            if (argc != 4) {
                status = STATUS_ERR_ARGC;
            } else {
                mode = flag[2];
                explicit_output_path = argv[3];
            }
        } else {
            if (argc != 3) {
                status = STATUS_ERR_ARGC;
            } else {
                mode = flag[1];
            }
        }
    }

    if (status == STATUS_OK) {
        if (mode != 'd' && mode != 'i' && mode != 's' && mode != 'a') {
            status = STATUS_ERR_INVALID_DATA;
        }
    }

    if (status == STATUS_OK) {
        status = build_output_path(input_path, explicit_output ? explicit_output_path : NULL, &output_path);
    }

    if (status == STATUS_OK) {
        struct stat input_info;
        struct stat output_info;

        if (stat(input_path, &input_info) != 0) {
            status = STATUS_ERR_FILE_OPEN;
        } else if (stat(output_path, &output_info) == 0 &&
                   input_info.st_dev == output_info.st_dev &&
                   input_info.st_ino == output_info.st_ino) {
            status = STATUS_ERR_SAME_FILE;
        }
    }

    if (status == STATUS_OK) {
        input_stream = fopen(input_path, "r");

        if (input_stream == NULL) {
            status = STATUS_ERR_FILE_OPEN;
        }
    }

    if (status == STATUS_OK) {
        output_stream = fopen(output_path, "w");

        if (output_stream == NULL) {
            status = STATUS_ERR_FILE_OPEN;

            fclose(input_stream);
            input_stream = NULL;
        }
    }

    if (status == STATUS_OK) {
        status = process_stream(input_stream, output_stream, mode);
    }

    if (input_stream != NULL) {
        fclose(input_stream);
    }

    if (output_stream != NULL) {
        fclose(output_stream);
    }

    free_path(output_path);

    if (status == STATUS_OK) {
        return 0;
    }

    switch (status) {
        case STATUS_ERR_ARGC:
            fprintf(stderr, "Ошибка: неверное количество аргументов командной строки.\n");
            break;

        case STATUS_ERR_INVALID_DATA:
            fprintf(stderr, "Ошибка: неверный формат флага или неподдерживаемый режим.\n");
            break;

        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Ошибка: недостаточно оперативной памяти.\n");
            break;

        case STATUS_ERR_FILE_OPEN:
            fprintf(stderr, "Ошибка: не удалось открыть файл.\n");
            break;

        case STATUS_ERR_FILE_READ:
            fprintf(stderr, "Ошибка: не удалось прочитать входной файл.\n");
            break;

        case STATUS_ERR_FILE_WRITE:
            fprintf(stderr, "Ошибка: не удалось записать выходной файл.\n");
            break;

        case STATUS_ERR_SAME_FILE:
            fprintf(stderr, "Ошибка: входной и выходной файлы совпадают.\n");
            break;

        default:
            fprintf(stderr, "Ошибка: неизвестная ошибка.\n");
            break;
    }

    return 1;
}