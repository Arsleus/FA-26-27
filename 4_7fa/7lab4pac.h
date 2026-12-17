#ifndef LAB7_PAC4
#define LAB7_PAC4

#include <stddef.h>
#include <stdio.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_ARGC,
    STATUS_ERR_ARGS,
    STATUS_ERR_MEMORY,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_DIV_ZERO,
    STATUS_ERR_UNDECLARED,
    STATUS_ERR_FILE_OPEN,
    STATUS_ERR_FILE_READ,
    STATUS_ERR_FILE_WRITE
} status_t;

typedef struct {
    char *name;
    int value;
} MemoryCell;

typedef struct {
    MemoryCell *cells;
    size_t size;
    size_t capacity;
} MemoryTable;

void table_free(MemoryTable *table);
status_t table_find(const MemoryTable *table, const char *name, size_t *index, int *found);
status_t table_get(const MemoryTable *table, const char *name, int *value);
status_t table_set(MemoryTable *table, const char *name, int value);
status_t apply_operation(int left, char op, int right, int *result);
status_t read_statement(FILE *file, char **statement, int *is_end);
status_t execute_statement(MemoryTable *table, const char *text, FILE *output);

#endif