#include <stdio.h>
#include <stdlib.h>
#include "7lab4pac.h"

static void print_error(status_t status) {
    switch (status) {
        case STATUS_ERR_ARGC:
            fprintf(stderr, "Error: expected exactly one argument: input file\n");
            break;
        case STATUS_ERR_FILE_OPEN:
            fprintf(stderr, "Error: cannot open input file\n");
            break;
        case STATUS_ERR_FILE_READ:
            fprintf(stderr, "Error: cannot read input file\n");
            break;
        case STATUS_ERR_FILE_WRITE:
            fprintf(stderr, "Error: cannot write output\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Error: out of memory\n");
            break;
        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Error: integer overflow\n");
            break;
        case STATUS_ERR_DIV_ZERO:
            fprintf(stderr, "Error: division by zero\n");
            break;
        case STATUS_ERR_UNDECLARED:
            printf("Error: use of undeclared variable\n");
            break;
        default:
            fprintf(stderr, "Error: internal error\n");
            break;
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    MemoryTable table = {NULL, 0, 0};
    char *statement;
    int is_end;
    status_t status;
    if (argc != 2) {
        print_error(STATUS_ERR_ARGC);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        print_error(STATUS_ERR_FILE_OPEN);
        return 1;
    }
    is_end = 0;
    status = STATUS_OK;
    while (!is_end && status == STATUS_OK) {
        status = read_statement(file, &statement, &is_end);
        if (status == STATUS_OK) {
            status = execute_statement(&table, statement, stdout);
            free(statement);
        }
    }
    fclose(file);
    table_free(&table);
    if (status != STATUS_OK) {
        print_error(status);
        return 1;
    }
    return 0;
}