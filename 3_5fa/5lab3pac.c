#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "5lab3pac.h"
#include <stdint.h>


void student_clear(Student *student) {
    if (student == NULL) {
        return;
    }

    free(student->surname);
    student->surname = NULL;

    free(student->name);
    student->name = NULL;

    free(student->group);
    student->group = NULL;

    free(student->marks);
    student->marks = NULL;

    student->id = 0;
}


status_t student_init(Student *student, int id, const char *surname, const char *name, const char *group, const unsigned char *marks) {
    if (student == NULL || surname == NULL || name == NULL ||
        group == NULL || marks == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (id < 0) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (surname[0] == '\0' || name[0] == '\0' || group[0] == '\0') {
        return STATUS_ERR_INVALID_DATA;
    }

    student->id = id;
    student->surname = NULL;
    student->name = NULL;
    student->group = NULL;
    student->marks = NULL;

    size_t surname_length = strlen(surname);
    size_t name_length = strlen(name);
    size_t group_length = strlen(group);

    student->surname = (char *)malloc((surname_length + 1) * sizeof(char));
    if (student->surname == NULL) {
        student_clear(student);
        return STATUS_ERR_MEMORY;
    }

    student->name = (char *)malloc((name_length + 1) * sizeof(char));
    if (student->name == NULL) {
        student_clear(student);
        return STATUS_ERR_MEMORY;
    }

    student->group = (char *)malloc((group_length + 1) * sizeof(char));
    if (student->group == NULL) {
        student_clear(student);
        return STATUS_ERR_MEMORY;
    }

    student->marks = (unsigned char *)malloc(STUDENT_MARKS_COUNT * sizeof(unsigned char));
    if (student->marks == NULL) {
        student_clear(student);
        return STATUS_ERR_MEMORY;
    }

    memcpy(student->surname, surname, surname_length);
    student->surname[surname_length] = '\0';

    memcpy(student->name, name, name_length);
    student->name[name_length] = '\0';

    memcpy(student->group, group, group_length);
    student->group[group_length] = '\0';

    memcpy(student->marks, marks, STUDENT_MARKS_COUNT * sizeof(unsigned char));

    return STATUS_OK;
}

static status_t read_line(FILE *file, char **out_line) {
    if (file == NULL || out_line == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    size_t capacity = 2;
    size_t length = 0;
    char *buffer = (char *)malloc(capacity * sizeof(char));

    if (buffer == NULL) {
        return STATUS_ERR_MEMORY;
    }

    int symbol = fgetc(file);

    while (symbol != EOF && symbol != '\n') {
        if (symbol == '\r') {
            symbol = fgetc(file);
            continue;
        }

        if (length + 1 >= capacity) {
            size_t new_capacity = length + 2;
            char *new_buffer = (char *)realloc(buffer, new_capacity * sizeof(char));

            if (new_buffer == NULL) {
                free(buffer);
                return STATUS_ERR_MEMORY;
            }

            buffer = new_buffer;
            capacity = new_capacity;
        }

        buffer[length] = (char)symbol;
        length++;
        symbol = fgetc(file);
    }

    if (length == 0 && symbol == EOF) {
        free(buffer);
        *out_line = NULL;
        return STATUS_OK;
    }

    buffer[length] = '\0';
    *out_line = buffer;

    return STATUS_OK;
}

status_t parse_id(const char *text, int *out_id) {
    if (text == NULL || out_id == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (text[0] == '\0') {
        return STATUS_ERR_INVALID_DATA;
    }

    size_t index = 0;
    int value = 0;

    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return STATUS_ERR_INVALID_DATA;
        }

        int digit = text[index] - '0';

        if (value > (INT_MAX - digit) / 10) {
            return STATUS_ERR_OVERFLOW;
        }

        value = value * 10 + digit;
        index++;
    }

    *out_id = value;

    return STATUS_OK;
}

static status_t split_fields(char *line, char **fields, size_t fields_count) {
    if (line == NULL || fields == NULL || fields_count == 0) {
        return STATUS_ERR_NULL_ARG;
    }

    size_t field_index = 0;
    size_t index = 0;
    int inside_field = 0;

    while (line[index] != '\0') {
        if (line[index] == ' ' || line[index] == '\t') {
            line[index] = '\0';
            inside_field = 0;
        } else if (inside_field == 0) {
            if (field_index == fields_count) {
                return STATUS_ERR_INVALID_DATA;
            }

            fields[field_index] = &line[index];
            field_index++;
            inside_field = 1;
        }

        index++;
    }

    if (field_index != fields_count) {
        return STATUS_ERR_INVALID_DATA;
    }

    return STATUS_OK;
}

static status_t validate_latin_word(const char *text) {
    if (text == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (text[0] == '\0') {
        return STATUS_ERR_INVALID_DATA;
    }

    size_t index = 0;

    while (text[index] != '\0') {
        if (!((text[index] >= 'A' && text[index] <= 'Z') ||
              (text[index] >= 'a' && text[index] <= 'z'))) {
            return STATUS_ERR_INVALID_DATA;
        }

        index++;
    }

    return STATUS_OK;
}

static status_t parse_mark(const char *text, unsigned char *out_mark) {
    if (text == NULL || out_mark == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (text[0] == '\0') {
        return STATUS_ERR_INVALID_DATA;
    }

    size_t index = 0;
    unsigned int value = 0;

    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return STATUS_ERR_INVALID_DATA;
        }

        unsigned int digit = (unsigned int)(text[index] - '0');

        if (value > (UINT_MAX - digit) / 10) {
            return STATUS_ERR_OVERFLOW;
        }

        value = value * 10 + digit;

        if (value > UCHAR_MAX) {
            return STATUS_ERR_INVALID_DATA;
        }

        index++;
    }

    *out_mark = (unsigned char)value;

    return STATUS_OK;
}

status_t students_load(const char *path, Student **out_students, size_t *out_count) {
    if (path == NULL || out_students == NULL || out_count == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    *out_students = NULL;
    *out_count = 0;

    FILE *file = fopen(path, "r");

    if (file == NULL) {
        return STATUS_ERR_FILE_OPEN;
    }

    Student *students = NULL;
    size_t count = 0;
    status_t status = STATUS_OK;

    while (status == STATUS_OK) {
        char *line = NULL;
        status = read_line(file, &line);

        if (status != STATUS_OK) {
            break;
        }

        if (line == NULL) {
            break;
        }

        if (line[0] == '\0') {
            free(line);
            continue;
        }

        char *fields[STUDENT_FIELDS_COUNT];
        status = split_fields(line, fields, STUDENT_FIELDS_COUNT);

        if (status != STATUS_OK) {
            free(line);
            break;
        }

        int id = 0;
        status = parse_id(fields[0], &id);

        if (status != STATUS_OK) {
            free(line);
            break;
        }
        
        for (size_t i = 0; i < count; i++) {
            if (students[i].id == id) {
                status = STATUS_ERR_INVALID_DATA;
                break;
            }
        }


        if (status != STATUS_OK) {
            free(line);
            break;
        }

        status = validate_latin_word(fields[1]);

        if (status != STATUS_OK) {
            free(line);
            break;
        }

        status = validate_latin_word(fields[2]);

        if (status != STATUS_OK) {
            free(line);
            break;
        }

        if (fields[3][0] == '\0') {
            status = STATUS_ERR_INVALID_DATA;
            free(line);
            break;
        }

        unsigned char marks[STUDENT_MARKS_COUNT];

        for (size_t i = 0; i < STUDENT_MARKS_COUNT; i++) {
            status = parse_mark(fields[4 + i], &marks[i]);

            if (status != STATUS_OK) {
                break;
            }
        }

        if (status != STATUS_OK) {
            free(line);
            break;
        }

        if (count > SIZE_MAX / sizeof(Student)) {
            status = STATUS_ERR_OVERFLOW;
            free(line);
            break;
        }

        Student *new_students = (Student *)realloc(students, (count + 1) * sizeof(Student));

        if (new_students == NULL) {
            status = STATUS_ERR_MEMORY;
            free(line);
            break;
        }

        students = new_students;

        status = student_init(&students[count], id, fields[1], fields[2], fields[3], marks);

        if (status != STATUS_OK) {
            free(line);
            break;
        }

        count++;
        free(line);
    }

    fclose(file);

    if (status != STATUS_OK) {
        students_free(students, count);
        return status;
    }

    *out_students = students;
    *out_count = count;

    return STATUS_OK;
}

void students_free(Student *students, size_t count) {
    if (students == NULL) {
        return;
    }

    for (size_t i = 0; i < count; i++) {
        student_clear(&students[i]);
    }

    free(students);
}

int student_compare_by_id(const void *left, const void *right) {
    const Student *first = (const Student *)left;
    const Student *second = (const Student *)right;

    if (first->id < second->id) {
        return -1;
    }

    if (first->id > second->id) {
        return 1;
    }

    return 0;
}


int student_compare_by_surname(const void *left, const void *right) {
    const Student *first = (const Student *)left;
    const Student *second = (const Student *)right;

    return strcmp(first->surname, second->surname);
}


int student_compare_by_name(const void *left, const void *right) {
    const Student *first = (const Student *)left;
    const Student *second = (const Student *)right;

    return strcmp(first->name, second->name);
}


int student_compare_by_group(const void *left, const void *right) {
    const Student *first = (const Student *)left;
    const Student *second = (const Student *)right;

    return strcmp(first->group, second->group);
}


status_t students_sort(Student *students, size_t count, student_comparator_t comparator) {
    if (students == NULL || comparator == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (count == 0) {
        return STATUS_OK;
    }

    qsort(students, count, sizeof(Student), comparator);

    return STATUS_OK;
}

status_t students_find(const Student *students, size_t count, student_field_t field, const char *query, size_t **out_indices, size_t *out_indices_count) {
    if (students == NULL || query == NULL || out_indices == NULL || out_indices_count == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (field != FIELD_SURNAME && field != FIELD_NAME && field != FIELD_GROUP) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (query[0] == '\0') {
        return STATUS_ERR_INVALID_DATA;
    }

    *out_indices = NULL;
    *out_indices_count = 0;

    size_t capacity = 0;
    size_t matches_count = 0;
    size_t *indices = NULL;

    for (size_t i = 0; i < count; i++) {
        const char *value = NULL;

        if (field == FIELD_SURNAME) {
            value = students[i].surname;
        } else if (field == FIELD_NAME) {
            value = students[i].name;
        } else {
            value = students[i].group;
        }

        if (strcmp(value, query) != 0) {
            continue;
        }

        if (matches_count == capacity) {
            size_t new_capacity = matches_count + 1;
            size_t *new_indices = (size_t *)realloc(indices, new_capacity * sizeof(size_t));

            if (new_indices == NULL) {
                free(indices);
                return STATUS_ERR_MEMORY;
            }

            indices = new_indices;
            capacity = new_capacity;
        }

        indices[matches_count] = i;
        matches_count++;
    }

    *out_indices = indices;
    *out_indices_count = matches_count;

    return STATUS_OK;
}

status_t students_find_by_id(const Student *students, size_t count, int id, size_t *out_index) {
    if (students == NULL || out_index == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (id < 0) {
        return STATUS_ERR_INVALID_DATA;
    }

    for (size_t i = 0; i < count; i++) {
        if (students[i].id == id) {
            *out_index = i;
            return STATUS_OK;
        }
    }

    return STATUS_ERR_NOT_FOUND;
}

double student_average_mark(const Student *student) {
    if (student == NULL || student->marks == NULL) {
        return 0.0;
    }

    unsigned int sum = 0;

    for (size_t i = 0; i < STUDENT_MARKS_COUNT; i++) {
        sum += (unsigned int)student->marks[i];
    }

    return (double)sum / (double)STUDENT_MARKS_COUNT;
}


status_t students_average_mark(const Student *students, size_t count, double *out_average) {
    if (students == NULL || out_average == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (count == 0) {
        return STATUS_ERR_INVALID_DATA;
    }

    double total = 0.0;

    for (size_t i = 0; i < count; i++) {
        total += student_average_mark(&students[i]);
    }

    *out_average = total / (double)count;

    return STATUS_OK;
}

status_t student_write_trace(const Student *student, FILE *trace_file) {
    if (student == NULL || trace_file == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (student->surname == NULL || student->name == NULL ||
        student->group == NULL || student->marks == NULL) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (fprintf(trace_file, "%d %s %s %s", student->id, student->surname, student->name, student->group) < 0) {
        return STATUS_ERR_FILE_WRITE;
    }

    for (size_t i = 0; i < STUDENT_MARKS_COUNT; i++) {
        if (fprintf(trace_file, " %u", (unsigned int)student->marks[i]) < 0) {
            return STATUS_ERR_FILE_WRITE;
        }
    }

    if (fprintf(trace_file, "\n") < 0) {
        return STATUS_ERR_FILE_WRITE;
    }

    return STATUS_OK;
}

status_t students_write_above_average(const Student *students, size_t count, double epsilon, FILE *trace_file) {
    if (students == NULL || trace_file == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (count == 0) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (epsilon <= 0.0) {
        return STATUS_ERR_INVALID_DATA;
    }

    double average = 0.0;
    status_t status = students_average_mark(students, count, &average);

    if (status != STATUS_OK) {
        return status;
    }

    for (size_t i = 0; i < count; i++) {
        double student_average = student_average_mark(&students[i]);

        if (student_average > average + epsilon) {
            status = student_write_trace(&students[i], trace_file);

            if (status != STATUS_OK) {
                return status;
            }
        }
    }

    return STATUS_OK;
}