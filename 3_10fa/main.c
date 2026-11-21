#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "10lab3pac.h"

static char *read_line(FILE *file) {
    size_t capacity = 2;
    size_t length = 0;
    char *buffer = (char *)malloc(capacity);
    if (buffer == NULL) return NULL;

    int c;
    while ((c = fgetc(file)) != EOF && c != '\n') {
        if (length + 1 >= capacity) {
            capacity = length + 2;
            char *new_buf = (char *)realloc(buffer, capacity);
            if (new_buf == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = new_buf;
        }
        buffer[length++] = (char)c;
    }

    if (length == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }

    buffer[length] = '\0';
    return buffer;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Ошибка: неверное количество аргументов\n");
        fprintf(stderr, "%s <input> <output>\n", argv[0]);
        return 1;
    }

    struct stat stat_in, stat_out;
    
    if (stat(argv[1], &stat_in) != 0) {
        fprintf(stderr, "Ошибка: не удалось найти входной файл '%s'.\n", argv[1]);
        return 1;
    }

    if (stat(argv[2], &stat_out) == 0) {
        if (stat_in.st_dev == stat_out.st_dev && stat_in.st_ino == stat_out.st_ino) {
            fprintf(stderr, "Ошибка: входной и выходной файлы указывают на один и тот же файл\n");
            return 1;
        }
    }

    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл '%s'.\n", argv[1]);
        return 1;
    }

    FILE *out = fopen(argv[2], "w");
    if (out == NULL) {
        fprintf(stderr, "Ошибка: не удалось создать файл '%s'.\n", argv[2]);
        fclose(in);
        return 1;
    }

    char *line = NULL;
    size_t line_num = 0;

    while ((line = read_line(in)) != NULL) {
        line_num++;
        
        const char *ptr = line;
        TreeNode *root = NULL;
        status_t st = parse_tree(&ptr, &root);

        const char *remaining = ptr;
        while (*remaining == ' ' || *remaining == '\t' || *remaining == '\r') {
            remaining++;
        }

        if (st != STATUS_OK || *remaining != '\0') {
            fprintf(stderr, "Ошибка в строке %zu: неверный формат выражения\n", line_num);
            if (st == STATUS_OK) {
                free_tree(root);
            }
        } else {
            print_tree(out, root, 0);
            fprintf(out, "\n");
            free_tree(root);
        }

        free(line);
    }
    if (fclose(in) != 0) {
        fprintf(stderr, "Ошибка: не удалось закрыть файл '%s'.\n", argv[1]);
        fclose(out);
        return 1;
    }

    if (fclose(out) != 0) {
        fprintf(stderr, "Ошибка: не удалось закрыть файл '%s'.\n", argv[2]);
        return 1;
    }

    return 0;
}