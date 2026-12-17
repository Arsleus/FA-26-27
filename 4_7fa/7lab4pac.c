#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include "7lab4pac.h"

void table_free(MemoryTable *table) {
    size_t i;
    if (table == NULL) {
        return;
    }
    for (i = 0; i < table->size; i++) {
        free(table->cells[i].name);
    }
    free(table->cells);
    table->cells = NULL;
    table->size = 0;
    table->capacity = 0;
}

status_t table_find(const MemoryTable *table, const char *name, size_t *index, int *found) {
    size_t low;
    size_t high;
    size_t mid;
    int cmp;
    if (table == NULL || name == NULL || index == NULL || found == NULL) {
        return STATUS_ERR_ARGS;
    }
    low = 0;
    high = table->size;
    while (low < high) {
        mid = low + (high - low) / 2;
        cmp = strcmp(table->cells[mid].name, name);
        if (cmp == 0) {
            *index = mid;
            *found = 1;
            return STATUS_OK;
        }
        if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    *index = low;
    *found = 0;
    return STATUS_OK;
}

status_t table_get(const MemoryTable *table, const char *name, int *value) {
    size_t index;
    int found;
    status_t status;
    if (table == NULL || name == NULL || value == NULL) {
        return STATUS_ERR_ARGS;
    }
    status = table_find(table, name, &index, &found);
    if (status != STATUS_OK) {
        return status;
    }
    if (!found) {
        return STATUS_ERR_UNDECLARED;
    }
    *value = table->cells[index].value;
    return STATUS_OK;
}

static status_t table_grow(MemoryTable *table) {
    size_t new_capacity;
    MemoryCell *new_cells;
    if (table == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (table->size < table->capacity) {
        return STATUS_OK;
    }
    if (table->capacity == 0) {
        new_capacity = 1;
    } else {
        if (table->capacity > SIZE_MAX / 2) {
            return STATUS_ERR_OVERFLOW;
        }
        new_capacity = table->capacity * 2;
    }
    if (new_capacity > SIZE_MAX / sizeof(MemoryCell)) {
        return STATUS_ERR_OVERFLOW;
    }
    new_cells = (MemoryCell *)realloc(table->cells, new_capacity * sizeof(MemoryCell));
    if (new_cells == NULL) {
        return STATUS_ERR_MEMORY;
    }
    table->cells = new_cells;
    table->capacity = new_capacity;
    return STATUS_OK;
}

static status_t duplicate_name(const char *name, char **copy) {
    size_t length;
    char *buffer;
    if (name == NULL || copy == NULL) {
        return STATUS_ERR_ARGS;
    }
    length = strlen(name);
    if (length > SIZE_MAX - 1) {
        return STATUS_ERR_OVERFLOW;
    }
    buffer = (char *)malloc((length + 1) * sizeof(char));
    if (buffer == NULL) {
        return STATUS_ERR_MEMORY;
    }
    memcpy(buffer, name, length + 1);
    *copy = buffer;
    return STATUS_OK;
}

static int compare_cells(const void *left, const void *right) {
    const MemoryCell *first = (const MemoryCell *)left;
    const MemoryCell *second = (const MemoryCell *)right;
    return strcmp(first->name, second->name);
}

status_t table_set(MemoryTable *table, const char *name, int value) {
    size_t index;
    int found;
    char *copy;
    status_t status;
    if (table == NULL || name == NULL) {
        return STATUS_ERR_ARGS;
    }
    status = table_find(table, name, &index, &found);
    if (status != STATUS_OK) {
        return status;
    }
    if (found) {
        table->cells[index].value = value;
        return STATUS_OK;
    }
    status = duplicate_name(name, &copy);
    if (status != STATUS_OK) {
        return status;
    }
    status = table_grow(table);
    if (status != STATUS_OK) {
        free(copy);
        return status;
    }
    table->cells[table->size].name = copy;
    table->cells[table->size].value = value;
    table->size++;
    qsort(table->cells, table->size, sizeof(MemoryCell), compare_cells);
    return STATUS_OK;
}

status_t apply_operation(int left, char op, int right, int *result) {
    if (result == NULL) {
        return STATUS_ERR_ARGS;
    }
    switch (op) {
        case '+':
            if ((right > 0 && left > INT_MAX - right) || (right < 0 && left < INT_MIN - right)) {
                return STATUS_ERR_OVERFLOW;
            }
            *result = left + right;
            return STATUS_OK;
        case '-':
            if ((right < 0 && left > INT_MAX + right) || (right > 0 && left < INT_MIN + right)) {
                return STATUS_ERR_OVERFLOW;
            }
            *result = left - right;
            return STATUS_OK;
        case '*':
            if (left > 0) {
                if ((right > 0 && left > INT_MAX / right) || (right <= 0 && right < INT_MIN / left)) {
                    return STATUS_ERR_OVERFLOW;
                }
            } else {
                if ((right > 0 && left < INT_MIN / right) || (right <= 0 && left != 0 && right < INT_MAX / left)) {
                    return STATUS_ERR_OVERFLOW;
                }
            }
            *result = left * right;
            return STATUS_OK;
        case '/':
        case '%':
            if (right == 0) {
                return STATUS_ERR_DIV_ZERO;
            }
            if (left == INT_MIN && right == -1) {
                return STATUS_ERR_OVERFLOW;
            }
            *result = (op == '/') ? left / right : left % right;
            return STATUS_OK;
        default:
            return STATUS_ERR_ARGS;
    }
}

status_t read_statement(FILE *file, char **statement, int *is_end) {
    char *buffer;
    char *grown;
    size_t length;
    int ch;
    if (file == NULL || statement == NULL || is_end == NULL) {
        return STATUS_ERR_ARGS;
    }
    buffer = (char *)malloc(sizeof(char));
    if (buffer == NULL) {
        return STATUS_ERR_MEMORY;
    }
    buffer[0] = '\0';
    length = 0;
    *is_end = 0;
    while ((ch = fgetc(file)) != EOF && ch != ';') {
        if (length > SIZE_MAX - 2) {
            free(buffer);
            return STATUS_ERR_OVERFLOW;
        }
        grown = (char *)realloc(buffer, (length + 2) * sizeof(char));
        if (grown == NULL) {
            free(buffer);
            return STATUS_ERR_MEMORY;
        }
        buffer = grown;
        buffer[length] = (char)ch;
        length++;
        buffer[length] = '\0';
    }
    if (ch == EOF) {
        if (ferror(file)) {
            free(buffer);
            return STATUS_ERR_FILE_READ;
        }
        *is_end = 1;
    }
    *statement = buffer;
    return STATUS_OK;
}

static status_t skip_whitespace(const char *text, size_t *pos) {
    if (text == NULL || pos == NULL) {
        return STATUS_ERR_ARGS;
    }
    while (text[*pos] == ' ' || text[*pos] == '\t' || text[*pos] == '\n' || text[*pos] == '\r') {
        (*pos)++;
    }
    return STATUS_OK;
}

static status_t read_name(const char *text, size_t *pos, char **name) {
    size_t start;
    size_t end;
    size_t length;
    char *result;
    if (text == NULL || pos == NULL || name == NULL) {
        return STATUS_ERR_ARGS;
    }
    start = *pos;
    end = start;
    while ((text[end] >= 'a' && text[end] <= 'z') || (text[end] >= 'A' && text[end] <= 'Z')) {
        end++;
    }
    length = end - start;
    if (length == 0) {
        *name = NULL;
        return STATUS_OK;
    }
    if (length > SIZE_MAX - 1) {
        return STATUS_ERR_OVERFLOW;
    }
    result = (char *)malloc((length + 1) * sizeof(char));
    if (result == NULL) {
        return STATUS_ERR_MEMORY;
    }
    memcpy(result, text + start, length);
    result[length] = '\0';
    *pos = end;
    *name = result;
    return STATUS_OK;
}

static status_t parse_operand(const MemoryTable *table, const char *text, size_t *pos, int *value) {
    int negative;
    unsigned int magnitude;
    unsigned int limit;
    unsigned int digit;
    size_t cursor;
    char *name;
    status_t status;
    if (table == NULL || text == NULL || pos == NULL || value == NULL) {
        return STATUS_ERR_ARGS;
    }
    cursor = *pos;
    negative = 0;
    if (text[cursor] == '-') {
        negative = 1;
        cursor++;
    }
    if (text[cursor] >= '0' && text[cursor] <= '9') {
        limit = (unsigned int)INT_MAX;
        if (negative) {
            limit++;
        }
        magnitude = 0;
        while (text[cursor] >= '0' && text[cursor] <= '9') {
            digit = (unsigned int)(text[cursor] - '0');
            if (magnitude > (limit - digit) / 10) {
                return STATUS_ERR_OVERFLOW;
            }
            magnitude = magnitude * 10 + digit;
            cursor++;
        }
        if (negative && magnitude == limit) {
            *value = INT_MIN;
        } else if (negative) {
            *value = -(int)magnitude;
        } else {
            *value = (int)magnitude;
        }
        *pos = cursor;
        return STATUS_OK;
    }
    status = read_name(text, pos, &name);
    if (status != STATUS_OK) {
        return status;
    }
    status = table_get(table, name, value);
    free(name);
    return status;
}

static status_t read_operator(const char *text, size_t *pos, char *op, int *found) {
    if (text == NULL || pos == NULL || op == NULL || found == NULL) {
        return STATUS_ERR_ARGS;
    }
    switch (text[*pos]) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
            *op = text[*pos];
            *found = 1;
            (*pos)++;
            return STATUS_OK;
        default:
            *found = 0;
            return STATUS_OK;
    }
}

static status_t execute_assignment(MemoryTable *table, const char *name, const char *text, size_t pos) {
    int left;
    int right;
    int result;
    char op;
    int found;
    status_t status;
    if (table == NULL || name == NULL || text == NULL) {
        return STATUS_ERR_ARGS;
    }
    status = parse_operand(table, text, &pos, &left);
    if (status != STATUS_OK) {
        return status;
    }
    status = read_operator(text, &pos, &op, &found);
    if (status != STATUS_OK) {
        return status;
    }
    if (!found) {
        return table_set(table, name, left);
    }
    status = parse_operand(table, text, &pos, &right);
    if (status != STATUS_OK) {
        return status;
    }
    status = apply_operation(left, op, right, &result);
    if (status != STATUS_OK) {
        return status;
    }
    return table_set(table, name, result);
}

static status_t execute_print(const MemoryTable *table, const char *name, FILE *output) {
    size_t i;
    int value;
    status_t status;
    if (table == NULL || output == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (name != NULL) {
        status = table_get(table, name, &value);
        if (status != STATUS_OK) {
            return status;
        }
        if (fprintf(output, "%d\n", value) < 0) {
            return STATUS_ERR_FILE_WRITE;
        }
        return STATUS_OK;
    }
    for (i = 0; i < table->size; i++) {
        if (fprintf(output, "%s = %d\n", table->cells[i].name, table->cells[i].value) < 0) {
            return STATUS_ERR_FILE_WRITE;
        }
    }
    return STATUS_OK;
}

status_t execute_statement(MemoryTable *table, const char *text, FILE *output) {
    size_t pos;
    char *name;
    char *target;
    status_t status;
    if (table == NULL || text == NULL || output == NULL) {
        return STATUS_ERR_ARGS;
    }
    pos = 0;
    status = skip_whitespace(text, &pos);
    if (status != STATUS_OK) {
        return status;
    }
    if (text[pos] == '\0') {
        return STATUS_OK;
    }
    status = read_name(text, &pos, &name);
    if (status != STATUS_OK) {
        return status;
    }
    if (name == NULL) {
        return STATUS_ERR_ARGS;
    }
    status = skip_whitespace(text, &pos);
    if (status != STATUS_OK) {
        free(name);
        return status;
    }
    if (text[pos] == '=') {
        pos++;
        status = execute_assignment(table, name, text, pos);
        free(name);
        return status;
    }
    if (strcmp(name, "print") == 0) {
        free(name);
        status = read_name(text, &pos, &target);
        if (status != STATUS_OK) {
            return status;
        }
        status = execute_print(table, target, output);
        free(target);
        return status;
    }
    free(name);
    return STATUS_ERR_ARGS;
}

