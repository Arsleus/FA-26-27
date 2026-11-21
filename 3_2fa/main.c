#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "2lab3pac.h"

static size_t read_size(void) {
    int c;
    while ((c = getchar()) == ' ' || c == '\n' || c == '\t' || c == '\r') { }
    
    if (c < '0' || c > '9') return 0; 

    size_t result = 0;
    while (c >= '0' && c <= '9') {
        size_t digit = (size_t)(c - '0');
        
        if (result > (SIZE_MAX - digit) / 10) {
            return 0;
        }
        result = result * 10 + digit;
        c = getchar();
    }
    
    if (c != EOF) {
        ungetc(c, stdin);
    }
    return result;
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        fprintf(stderr, "Ошибка ввода\n");
        fprintf(stderr, "%s\n", argv[0]);
        return 1;
    }

    size_t n = read_size();
    size_t k = read_size();

    if (n == 0 || k == 0) {
        fprintf(stderr, "n и k должны быть положительными числами в пределах SIZE_MAX\n");
        return 1;
    }

    if (n > SIZE_MAX / sizeof(Talk)) {
        fprintf(stderr, "Переполнение при выделении памяти\n");
        return 1;
    }

    Talk *talks = (Talk *)malloc(n * sizeof(Talk));
    if (talks == NULL) {
        fprintf(stderr, "Недостаточно памяти\n");
        return 1;
    }

    for (size_t i = 0; i < n; i++) {
        size_t id_raw = read_size();
        unsigned int start_h = 0, start_m = 0;
        unsigned int finish_h = 0, finish_m = 0;
        
        if (id_raw == 0) {
            fprintf(stderr, "id положительный должен быть\n");
            free(talks);
            return 1;
        }

        unsigned int id = (unsigned int)id_raw;

        if (scanf(" %u:%u %u:%u", &start_h, &start_m, &finish_h, &finish_m) != 4) {
            fprintf(stderr, "Неверный формат ввода\n");
            free(talks);
            return 1;
        }

        if (start_h > 23 || start_m > 59 || finish_h > 23 || finish_m > 59) {
            fprintf(stderr, "Некорректное время\n");
            free(talks);
            return 1;
        }

        unsigned int start = start_h * 60 + start_m;
        unsigned int finish = finish_h * 60 + finish_m;

        if (start >= finish) {
            fprintf(stderr, "Начало должно быть строго меньше конца\n");
            free(talks);
            return 1;
        }

        talks[i].id = id;
        talks[i].start_time = start;
        talks[i].finish_time = finish;
    }

    size_t max_talks = 0;
    status_t st = find_max_talks(talks, n, k, &max_talks);
    
    free(talks);

    if (st != STATUS_OK) {
        fprintf(stderr, "Ошибка выполнения (код %d)\n", st);
        return 1;
    }

    printf("%zu\n", max_talks);

    return 0;
}