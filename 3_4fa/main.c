#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "4lab3pac.h"

static char *read_string(void) {
    size_t capacity = 2;
    size_t length = 0;
    char *buffer = (char *)malloc(capacity);
    if (buffer == NULL) return NULL;

    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (c == '\r') continue;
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

static void print_mail(const Mail *mail) {
    if (mail == NULL) return;
    
    printf("  Трек-номер: %s\n", mail->tracking_number.data);
    printf("  Адрес: г. %s, ул. %s, д. %d", 
           mail->recipient.city.data, 
           mail->recipient.street.data, 
           mail->recipient.house_number);
    
    if (mail->recipient.building.length > 0) {
        printf(", корп. %s", mail->recipient.building.data);
    }
    
    printf(", кв. %d, индекс: %s\n", 
           mail->recipient.apartment_number, 
           mail->recipient.postal_code.data);
           
    printf("  Вес: %.2f\n", mail->weight);
    printf("  Время заказа: %s\n", mail->creation_time.data);
    
    if (mail->delivery_time.length > 0) {
        printf("  Доставлено: %s\n", mail->delivery_time.data);
    } else {
        printf("  Не доставлено\n");
    }
}

static void demo_string(void) {
    String a = {0};
    String b = {0};
    String c = {0};
    String *d = NULL;
    int cmp = 0;
    int eq = 0;

    if (string_create("abc", &a) != STATUS_OK ||
        string_create("abcd", &b) != STATUS_OK) {
        string_free(&a);
        string_free(&b);
        return;
    }

    string_compare(&a, &b, &cmp);
    string_equals(&a, &a, &eq);

    printf("a: %s\n", a.data);
    printf("b: %s\n", b.data);
    printf("compare: %d\n", cmp);
    printf("equals: %d\n", eq);

    if (string_copy(&c, &a) == STATUS_OK &&
        string_copy_new(&a, &d) == STATUS_OK &&
        string_concat(&c, &b) == STATUS_OK) {
        printf("copy: %s\n", c.data);
        printf("copy_new: %s\n", d->data);
    }

    string_free(&a);
    string_free(&b);
    string_free(&c);
    string_free(d);
    free(d);
}

int main(void) {
    printf("Почтового отделение\n");
    
    char *city = NULL;
    while (city == NULL || strlen(city) == 0) {
        free(city);
        printf("Город: ");
        city = read_string();
    }

    char *street = NULL;
    while (street == NULL || strlen(street) == 0) {
        free(street);
        printf("Улица: ");
        street = read_string();
    }

    printf("Номер дома: ");
    int house = 0;
    if (scanf("%d", &house) != 1 || house <= 0) {
        fprintf(stderr, "Ошибка ввода номера дома\n");
        free(city);
        free(street);
        return 1;
    }
    getchar();

    printf("Корпус (если есть): ");
    char *building = read_string();
    if (building == NULL) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        free(city);
        free(street);
        return 1;
    }

    printf("Квартира: ");
    int apt = 0;
    if (scanf("%d", &apt) != 1 || apt <= 0) {
        fprintf(stderr, "Ошибка ввода номера квартиры\n");
        free(city);
        free(street);
        free(building);
        return 1;
    }
    getchar();

    printf("Индекс: ");
    char *postal = read_string();
    if (postal == NULL) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        free(city);
        free(street);
        free(building);
        return 1;
    }

    Address office_addr = {0};
    status_t st = address_create(&office_addr, city, street, house, building, apt, postal);
    
    free(city);
    free(street);
    free(building);
    free(postal);

    if (st != STATUS_OK) {
        fprintf(stderr, "Ошибка создания адреса отделения (код %d)\n", st);
        return 1;
    }

    Post my_post = {0};
    st = post_init(&my_post, &office_addr);
    address_free(&office_addr);

    if (st != STATUS_OK) {
        fprintf(stderr, "Ошибка инициализации отделения (код %d)\n", st);
        return 1;
    }

    printf("\n\n");
    
    int choice = -1;
    while (choice != 0) {
        printf("1 - Добавить письмо\n");
        printf("2 - Удалить письмо по трек-номеру\n");
        printf("3 - Найти письмо по трек-номеру\n");
        printf("4 - Отсортировать и вывести все письма\n");
        printf("5 - Показать доставленные письма\n");
        printf("6 - Показать просроченные письма\n");
        printf("7 - Демонстрация String\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Ошибка ввода\n");
            break;
        }
        getchar(); 

        switch (choice) {
            case 1: {
                printf("Добавление письма\n");
                printf("Город получателя: ");
                char *rcity = read_string();
                if (rcity == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    break;
                }
                printf("Улица: ");
                char *rstreet = read_string();
                if (rstreet == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    free(rcity);
                    break;
                }
                printf("Номер дома: ");
                int rhouse = 0;
                if (scanf("%d", &rhouse) != 1 || rhouse <= 0) {
                    fprintf(stderr, "Ошибка ввода номера дома получателя\n");
                    free(rcity);
                    free(rstreet);
                    break;
                }
                getchar();
                printf("Корпус (если есть): ");
                char *rbuilding = read_string();
                if (rbuilding == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    free(rcity);
                    free(rstreet);
                    break;
                }
                printf("Квартира: ");
                int rapt = 0;
                if (scanf("%d", &rapt) != 1 || rapt <= 0) {
                    fprintf(stderr, "Ошибка ввода номера квартиры получателя\n");
                    free(rcity);
                    free(rstreet);
                    break;
                }
                getchar();
                printf("Индекс получателя: ");
                char *rpostal = read_string();
                if (rpostal == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    free(rcity);
                    free(rstreet);
                    free(rbuilding);
                    break;
                }

                Address rec_addr = {0};
                st = address_create(&rec_addr, rcity, rstreet, rhouse, rbuilding, rapt, rpostal);
                
                free(rcity);
                free(rstreet);
                free(rbuilding);
                free(rpostal);

                if (st != STATUS_OK) {
                    printf("Ошибка создания адреса получателя\n");
                    break;
                }

                printf("Вес письма: ");
                double weight = 0.0;
                if (scanf("%lf", &weight) != 1) {
                    fprintf(stderr, "Ошибка ввода веса письма\n");
                    address_free(&rec_addr);
                    break;
                }
                getchar();

                printf("Трек-номер: ");
                char *tracking = read_string();
                if (tracking == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    address_free(&rec_addr);
                    break;
                }
                printf("Время заказа (dd:MM:yyyy hh:mm:ss): ");
                char *created = read_string();
                if (created == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    free(tracking);
                    address_free(&rec_addr);
                    break;
                }
                printf("Время вручения (если доставлено): ");
                char *delivered = read_string();
                if (delivered == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    free(tracking);
                    free(created);
                    address_free(&rec_addr);
                    break;
                }

                Mail new_mail = {0};
                st = mail_create(&new_mail, &rec_addr, weight, MAIL_WEIGHT_EPSILON, tracking, created, delivered);
                
                free(tracking);
                free(created);
                free(delivered);
                address_free(&rec_addr);

                if (st == STATUS_OK) {
                    st = post_add_mail(&my_post, &new_mail);
                    if (st == STATUS_OK) {
                        printf("\n");
                    } else {
                        printf("Ошибка добавления в отделение\n");
                    }
                    mail_free(&new_mail);
                } else {
                    printf("Ошибка создания письма\n");
                }
                break;
            }
            case 2: {
                printf("Удаление письма\n");
                printf("Введите трек-номер для удаления: ");
                char *del_track = read_string();
                if (del_track == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    break;
                }
                if (del_track != NULL) {
                    st = post_remove_mail(&my_post, del_track);
                    if (st == STATUS_OK) {
                        printf("\n");
                    } else if (st == STATUS_ERR_NOT_FOUND || st == STATUS_ERR_INVALID_DATA) {
                        printf("Письмо не найдено\n");
                    } else {
                        printf("Ошибка удаления (код %d).\n", st);
                    }
                    free(del_track);
                }
                break;
            }
            case 3: {
                printf("Поиск письма\n");
                printf("Введите трек-номер: ");
                char *search_track = read_string();
                if (search_track == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти\n");
                    break;
                }
                if (search_track != NULL) {
                    Mail *found_mail = NULL;
                    st = post_find_by_tracking(&my_post, search_track, &found_mail);
                    
                    if (st == STATUS_OK && found_mail != NULL) {
                        printf("Найдено письмо:\n");
                        print_mail(found_mail);
                    } else {
                        printf("Письмо не найдено.\n");
                    }
                    free(search_track);
                }
                break;
            }
            case 4: {
                printf("Сортировка и вывод всех писем\n");
                post_sort_mails(&my_post);
                
                if (my_post.mails_count == 0) {
                    printf("В отделении нет писем\n");
                } else {
                    for (size_t i = 0; i < my_post.mails_count; i++) {
                        print_mail(&my_post.mails[i]);
                        printf("\n");
                    }
                }
                break;
            }
            case 5: {
                printf("Доставленные письма\n");
                Mail **delivered = NULL;
                size_t delivered_count = 0;
                st = post_find_delivered(&my_post, &delivered, &delivered_count);
                
                if (st == STATUS_OK) {
                    if (delivered_count == 0) {
                        printf("Доставленных писем нет\n");
                    } else {
                        for (size_t i = 0; i < delivered_count; i++) {
                            print_mail(delivered[i]);
                            printf("\n");
                        }
                    }
                } else {
                    printf("Ошибка поиска доставленных (код %d)\n", st);
                }
                free(delivered);
                break;
            }
            case 6: {
                printf("Просроченные письма\n");
                Mail **overdue = NULL;
                size_t overdue_count = 0;
                st = post_find_overdue(&my_post, &overdue, &overdue_count);
                
                if (st == STATUS_OK) {
                    if (overdue_count == 0) {
                        printf("Просроченных писем нет\n");
                    } else {
                        for (size_t i = 0; i < overdue_count; i++) {
                            print_mail(overdue[i]);
                            printf("\n");
                        }
                    }
                } else {
                    printf("Ошибка поиска просроченных (код %d)\n", st);
                }
                free(overdue);
                break;
            }
            case 7:
                demo_string();
                break;
            case 0:
                printf("Завершение\n");
                break;
            default:
                printf("Неверный выбор\n");
                break;
        }
        printf("\n");
    }

    post_free(&my_post);
    return 0;
}