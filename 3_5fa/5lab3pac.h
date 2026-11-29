#ifndef LAB5_PAC3_H
#define LAB5_PAC3_H

#include <stddef.h>
#include <stdio.h>

#define STUDENT_MARKS_COUNT 5
#define STUDENT_FIELDS_COUNT 9

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_ARGC,
    STATUS_ERR_MEMORY,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_INVALID_DATA,
    STATUS_ERR_FILE_OPEN,
    STATUS_ERR_FILE_READ,
    STATUS_ERR_FILE_WRITE,
    STATUS_ERR_NOT_FOUND,
    STATUS_ERR_INTERNAL
} status_t;

typedef enum {
    FIELD_ID = 0,
    FIELD_SURNAME,
    FIELD_NAME,
    FIELD_GROUP
} student_field_t;

typedef struct {
    int id;
    char *surname;
    char *name;
    char *group;
    unsigned char *marks;
} Student;

typedef int (*student_comparator_t)(
    const void *left,
    const void *right
);

status_t student_init(Student *student, int id, const char *surname, const char *name, const char *group, const unsigned char *marks);
void student_clear(Student *student);
status_t students_load(const char *path, Student **out_students, size_t *out_count);
void students_free(Student *students, size_t count);
status_t students_find(const Student *students, size_t count, student_field_t field, const char *query, size_t **out_indices, size_t *out_indices_count);
status_t students_find_by_id(const Student *students, size_t count, int id, size_t *out_index);
status_t students_sort(Student *students, size_t count, student_comparator_t comparator);
int student_compare_by_id(const void *left, const void *right);
int student_compare_by_surname(const void *left, const void *right);
int student_compare_by_name(const void *left, const void *right);
int student_compare_by_group(const void *left, const void *right);
double student_average_mark(const Student *student);
status_t students_average_mark(const Student *students, size_t count, double *out_average);
status_t student_write_trace(const Student *student, FILE *trace_file);
status_t students_write_above_average(const Student *students, size_t count, double epsilon, FILE *trace_file);
status_t parse_id(const char *text, int *out_id);

#endif