#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "5lab3pac.h"
#include <sys/stat.h>

#define EPSILON 0.000001


static char *read_string(void) {
    size_t capacity = 2;
    size_t length = 0;
    char *buffer = (char *)malloc(capacity * sizeof(char));

    if (buffer == NULL) {
        return NULL;
    }

    int symbol = getchar();

    while (symbol != EOF && symbol != '\n') {
        if (symbol == '\r') {
            symbol = getchar();
            continue;
        }

        if (length + 1 >= capacity) {
            size_t new_capacity = length + 2;
            char *new_buffer = (char *)realloc(buffer, new_capacity * sizeof(char));

            if (new_buffer == NULL) {
                free(buffer);
                return NULL;
            }

            buffer = new_buffer;
            capacity = new_capacity;
        }

        buffer[length] = (char)symbol;
        length++;
        symbol = getchar();
    }

    if (length == 0 && symbol == EOF) {
        free(buffer);
        return NULL;
    }

    buffer[length] = '\0';

    return buffer;
}

static void print_menu(void) {
    printf("1 - Поиск студентов по фамилии\n");
    printf("2 - Поиск студентов по имени\n");
    printf("3 - Поиск студентов по группе\n");
    printf("4 - Поиск студента по ID\n");
    printf("5 - Сортировка по ID\n");
    printf("6 - Сортировка по фамилии\n");
    printf("7 - Сортировка по имени\n");
    printf("8 - Сортировка по группе\n");
    printf("9 - Студенты с баллом выше среднего\n");
    printf("0 - Выход\n");
    printf("Выбор: ");
}


static void print_status(status_t status) {
    switch (status) {
        case STATUS_OK:
            printf("Операция выполнена\n");
            break;
        case STATUS_ERR_ARGC:
            fprintf(stderr, "Неверное количество аргументов командной строки\n");
            break;
        case STATUS_ERR_MEMORY:
            fprintf(stderr, "Недостаточно памяти\n");
            break;
        case STATUS_ERR_NULL_ARG:
            fprintf(stderr, "Внутренняя ошибка: нулевой аргумент\n");
            break;
        case STATUS_ERR_OVERFLOW:
            fprintf(stderr, "Переполнение числа\n");
            break;
        case STATUS_ERR_INVALID_DATA:
            fprintf(stderr, "Некорректные данные\n");
            break;
        case STATUS_ERR_FILE_OPEN:
            fprintf(stderr, "Не удалось открыть файл\n");
            break;
        case STATUS_ERR_FILE_READ:
            fprintf(stderr, "Ошибка чтения файла\n");
            break;
        case STATUS_ERR_FILE_WRITE:
            fprintf(stderr, "Ошибка записи в файл\n");
            break;
        case STATUS_ERR_NOT_FOUND:
            printf("Студенты не найдены\n");
            break;
        default:
            fprintf(stderr, "Внутренняя ошибка\n");
            break;
    }
}

static status_t write_found_students(const Student *students, const size_t *indices, size_t indices_count, FILE *trace_file) {
    if (students == NULL || indices == NULL || trace_file == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    status_t status = STATUS_OK;

    for (size_t i = 0; i < indices_count; i++) {
        status = student_write_trace(&students[indices[i]], trace_file);

        if (status != STATUS_OK) {
            break;
        }
    }

    return status;
}

static status_t write_all_students(const Student *students, size_t count, FILE *trace_file) {
    if (students == NULL || trace_file == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    status_t status = STATUS_OK;

    for (size_t i = 0; i < count; i++) {
        status = student_write_trace(&students[i], trace_file);

        if (status != STATUS_OK) {
            break;
        }
    }

    return status;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Неверное количество аргументов\n");
        fprintf(stderr, "%s <входной> <файл>\n", argv[0]);
        return 1;
    }

    struct stat input_stat;
    struct stat trace_stat;

    if (stat(argv[1], &input_stat) != 0) {
        print_status(STATUS_ERR_FILE_OPEN);
        return 1;
    }

    if (stat(argv[2], &trace_stat) == 0) {
        if (input_stat.st_dev == trace_stat.st_dev &&
            input_stat.st_ino == trace_stat.st_ino) {
            print_status(STATUS_ERR_INVALID_DATA);
            return 1;
        }
    }

    Student *students = NULL;
    size_t count = 0;

    status_t status = students_load(argv[1], &students, &count);

    if (status != STATUS_OK) {
        print_status(status);
        return 1;
    }

    FILE *trace_file = fopen(argv[2], "a");

    if (trace_file == NULL) {
        print_status(STATUS_ERR_FILE_OPEN);
        students_free(students, count);
        return 1;
    }

    int choice = -1;

    while (choice != 0) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            print_status(STATUS_ERR_INVALID_DATA);
            break;
        }

        getchar();

        switch (choice) {
            case 1:
            case 2:
            case 3: {
                printf("Введите значение: ");

                char *query = read_string();

                if (query == NULL) {
                    print_status(STATUS_ERR_MEMORY);
                    break;
                }

                student_field_t field = FIELD_SURNAME;

                if (choice == 2) {
                    field = FIELD_NAME;
                } else if (choice == 3) {
                    field = FIELD_GROUP;
                }

                size_t *indices = NULL;
                size_t indices_count = 0;

                status = students_find(students, count, field, query, &indices, &indices_count);

                if (status == STATUS_OK) {
                    if (indices_count == 0) {
                        status = STATUS_ERR_NOT_FOUND;
                    } else {
                        status = write_found_students(students, indices, indices_count, trace_file);
                        if (status == STATUS_OK) {
                            if (fflush(trace_file) != 0) {
                                status = STATUS_ERR_FILE_WRITE;
                            }
                        }
                    }
                }

                free(indices);
                free(query);

                print_status(status);
                break;
            }
            case 4: {
                printf("Введите ID: ");

                char *id_text = read_string();

                if (id_text == NULL) {
                    print_status(STATUS_ERR_MEMORY);
                    break;
                }

                int id = 0;
                status = parse_id(id_text, &id);

                if (status == STATUS_OK) {
                    size_t index = 0;
                    status = students_find_by_id(students, count, id, &index);

                    if (status == STATUS_OK) {
                        status = student_write_trace(&students[index], trace_file);
                    }
                }

                free(id_text);

                print_status(status);
                break;
            }
            case 5:
                status = students_sort(students, count, student_compare_by_id);

                if (status == STATUS_OK) {
                    status = write_all_students(students, count, trace_file);

                    if (status == STATUS_OK) {
                        if (fflush(trace_file) != 0) {
                            status = STATUS_ERR_FILE_WRITE;
                        }
                    }
                }

                print_status(status);
                break;
            case 6:
                status = students_sort(students, count, student_compare_by_surname);

                if (status == STATUS_OK) {
                    status = write_all_students(students, count, trace_file);

                    if (status == STATUS_OK) {
                        if (fflush(trace_file) != 0) {
                            status = STATUS_ERR_FILE_WRITE;
                        }
                    }
                }

                print_status(status);
                break;

            case 7:
                status = students_sort(students, count, student_compare_by_name);

                if (status == STATUS_OK) {
                    status = write_all_students(students, count, trace_file);

                    if (status == STATUS_OK) {
                        if (fflush(trace_file) != 0) {
                            status = STATUS_ERR_FILE_WRITE;
                        }
                    }
                }

                print_status(status);
                break;

            case 8:
                status = students_sort(students, count, student_compare_by_group);

                if (status == STATUS_OK) {
                    status = write_all_students(students, count, trace_file);

                    if (status == STATUS_OK) {
                        if (fflush(trace_file) != 0) {
                            status = STATUS_ERR_FILE_WRITE;
                        }
                    }
                }

                print_status(status);
                break;
            case 9:
                status = students_write_above_average(students, count, EPSILON, trace_file);
                if (status == STATUS_OK) {
                    if (fflush(trace_file) != 0) {
                        status = STATUS_ERR_FILE_WRITE;
                    }
                }
                print_status(status);
                break;
            case 0:
                printf("Завершение\n");
                break;
            default:
                print_status(STATUS_ERR_INVALID_DATA);
                break;
        }

        printf("\n");
    }

    fclose(trace_file);
    students_free(students, count);

    return 0;
}