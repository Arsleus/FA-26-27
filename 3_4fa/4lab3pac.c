#include "4lab3pac.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#define MAIL_DELIVERY_DEADLINE_DAYS ((time_t)14)
#define SECONDS_PER_DAY ((time_t)24 * (time_t)60 * (time_t)60)
#define MAIL_DELIVERY_DEADLINE_SECONDS \
    (MAIL_DELIVERY_DEADLINE_DAYS * SECONDS_PER_DAY)

status_t string_create(const char *src, String *out_str) {
    if (src == NULL || out_str == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    size_t len = strlen(src);
    
    if (len > (size_t)INT_MAX) {
        return STATUS_ERR_OVERFLOW;
    }
    
    out_str->data = (char *)malloc(len + 1);
    if (out_str->data == NULL) {
        return STATUS_ERR_MEMORY;
    }

    memcpy(out_str->data, src, len + 1);
    out_str->length = (int)len;

    return STATUS_OK;
}

void string_free(String *str) {
    if (str == NULL) {
        return;
    }
    
    free(str->data);
    str->data = NULL;
    str->length = 0;
}

status_t string_compare(const String *s1, const String *s2, int *out_cmp) {
    if (s1 == NULL || s2 == NULL || s1->data == NULL || s2->data == NULL || out_cmp == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (s1->length < s2->length) {
        *out_cmp = -1;
        return STATUS_OK;
    }
    if (s1->length > s2->length) {
        *out_cmp = 1;
        return STATUS_OK;
    }

    for (int i = 0; i < s1->length; i++) {
        if (s1->data[i] < s2->data[i]) {
            *out_cmp = -1;
            return STATUS_OK;
        }
        if (s1->data[i] > s2->data[i]) {
            *out_cmp = 1;
            return STATUS_OK;
        }
    }

    *out_cmp = 0;
    return STATUS_OK;
}

status_t string_equals(const String *s1, const String *s2, int *out_eq) {
    if (out_eq == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    int cmp_result = 0;
    status_t st = string_compare(s1, s2, &cmp_result);
    
    if (st != STATUS_OK) {
        return st;
    }

    *out_eq = (cmp_result == 0) ? 1 : 0;
    return STATUS_OK;
}

status_t string_copy(String *dest, const String *src) {
    if (dest == NULL || src == NULL || src->data == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (dest == src) {
        return STATUS_OK;
    }

    size_t len = (size_t)src->length;

    char *new_data = (char *)realloc(dest->data, len + 1);
    if (new_data == NULL) {
        return STATUS_ERR_MEMORY;
    }

    dest->data = new_data;
    memcpy(dest->data, src->data, len + 1);
    dest->length = src->length;

    return STATUS_OK;
}

status_t string_copy_new(const String *src, String **out_str) {
    if (src == NULL || src->data == NULL || out_str == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    *out_str = NULL;

    String *new_str = (String *)malloc(sizeof(String));
    if (new_str == NULL) {
        return STATUS_ERR_MEMORY;
    }

    size_t len = (size_t)src->length;
    new_str->data = (char *)malloc(len + 1);
    if (new_str->data == NULL) {
        free(new_str);
        return STATUS_ERR_MEMORY;
    }

    memcpy(new_str->data, src->data, len + 1);
    new_str->length = src->length;

    *out_str = new_str;
    return STATUS_OK;
}

status_t string_concat(String *dest, const String *src) {
    if (dest == NULL || src == NULL || dest->data == NULL || src->data == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (dest->length > INT_MAX - src->length) {
        return STATUS_ERR_OVERFLOW;
    }

    int new_len = dest->length + src->length;
    size_t alloc_size = (size_t)new_len + 1;

    char *temp_src = NULL;
    if (dest == src || dest->data == src->data) {
        temp_src = (char *)malloc((size_t)src->length + 1);
        if (temp_src == NULL) {
            return STATUS_ERR_MEMORY;
        }
        memcpy(temp_src, src->data, (size_t)src->length + 1);
    }

    const char *src_data = (temp_src != NULL) ? temp_src : src->data;

    char *new_data = (char *)realloc(dest->data, alloc_size);
    if (new_data == NULL) {
        free(temp_src);
        return STATUS_ERR_MEMORY;
    }

    dest->data = new_data;
    memcpy(dest->data + dest->length, src_data, (size_t)src->length + 1);
    dest->length = new_len;

    free(temp_src);
    return STATUS_OK;
}

static int is_digits_exact_len(const char *str, size_t expected_len) {
    if (str == NULL) {
        return 0;
    }
    size_t len = 0;
    while (str[len] != '\0') {
        if (!isdigit((unsigned char)str[len])) {
            return 0;
        }
        len++;
    }
    return (len == expected_len) ? 1 : 0;
}

status_t address_create(Address *addr, const char *city, const char *street, unsigned int house, const char *building, unsigned int apt, const char *postal) {
    if (addr == NULL || city == NULL || street == NULL || building == NULL || postal == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (city[0] == '\0' || street[0] == '\0' || house == 0 || apt == 0 || !is_digits_exact_len(postal, 6)) {
        return STATUS_ERR_INVALID_DATA;
    }

    addr->house_number = house;
    addr->apartment_number = apt;

    status_t st = string_create(city, &addr->city);
    if (st != STATUS_OK) return st;

    st = string_create(street, &addr->street);
    if (st != STATUS_OK) {
        string_free(&addr->city);
        return st;
    }

    st = string_create(building, &addr->building);
    if (st != STATUS_OK) {
        string_free(&addr->city);
        string_free(&addr->street);
        return st;
    }

    st = string_create(postal, &addr->postal_code);
    if (st != STATUS_OK) {
        string_free(&addr->city);
        string_free(&addr->street);
        string_free(&addr->building);
        return st;
    }

    return STATUS_OK;
}

void address_free(Address *addr) {
    if (addr == NULL) {
        return;
    }

    string_free(&addr->city);
    string_free(&addr->street);
    string_free(&addr->building);
    string_free(&addr->postal_code);

    addr->house_number = 0;
    addr->apartment_number = 0;
}

static time_t parse_time(const String *time_str) {
    if (time_str == NULL || time_str->data == NULL || time_str->length != 19) {
        return (time_t)-1;
    }

    const char *str = time_str->data;
    if (str[2] != ':' || str[5] != ':' || str[10] != ' ' || str[13] != ':' || str[16] != ':') {
        return (time_t)-1;
    }

    for (size_t i = 0; i < 19; i++) {
        if (i == 2 || i == 5 || i == 10 || i == 13 || i == 16) {
            continue;
        }
        if (!isdigit((unsigned char)str[i])) {
            return (time_t)-1;
        }
    }

    int d, m, y, h, min, s;
    int parsed = sscanf(str, "%2d:%2d:%4d %2d:%2d:%2d", &d, &m, &y, &h, &min, &s);
    if (parsed != 6) {
        return (time_t)-1;
    }

    if (d < 1 || d > 31 || m < 1 || m > 12 || y < 1900) {
        return (time_t)-1;
    }
    if (h < 0 || h > 23 || min < 0 || min > 59 || s < 0 || s > 59) {
        return (time_t)-1;
    }

    struct tm tm_struct = {0};
    tm_struct.tm_mday = d;
    tm_struct.tm_mon = m - 1;
    tm_struct.tm_year = y - 1900;
    tm_struct.tm_hour = h;
    tm_struct.tm_min = min;
    tm_struct.tm_sec = s;
    tm_struct.tm_isdst = -1;

    return mktime(&tm_struct);
}

status_t mail_create(Mail *mail, const Address *recipient, double weight, double epsilon, const char *tracking, const char *created, const char *delivered) {
    if (mail == NULL || recipient == NULL || tracking == NULL || created == NULL || delivered == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (isnan(weight) || isinf(weight) || isnan(epsilon) || isinf(epsilon) || epsilon <= 0.0) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (weight < -epsilon || !is_digits_exact_len(tracking, 14)) {
        return STATUS_ERR_INVALID_DATA;
    }

    String tmp_created = { (char *)created, (int)strlen(created) };
    time_t t_created = parse_time(&tmp_created);
    if (t_created == (time_t)-1) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (delivered[0] != '\0') {
        String tmp_delivered = { (char *)delivered, (int)strlen(delivered) };
        time_t t_delivered = parse_time(&tmp_delivered);
        if (t_delivered == (time_t)-1 || t_delivered < t_created) {
            return STATUS_ERR_INVALID_DATA;
        }
    }

    mail->weight = (weight < 0.0) ? 0.0 : weight;

    status_t st = address_create(&mail->recipient, 
                                 recipient->city.data, 
                                 recipient->street.data, 
                                 recipient->house_number, 
                                 recipient->building.data, 
                                 recipient->apartment_number, 
                                 recipient->postal_code.data);
    if (st != STATUS_OK) {
        return st;
    }

    st = string_create(tracking, &mail->tracking_number);
    if (st != STATUS_OK) {
        address_free(&mail->recipient);
        return st;
    }

    st = string_create(created, &mail->creation_time);
    if (st != STATUS_OK) {
        string_free(&mail->tracking_number);
        address_free(&mail->recipient);
        return st;
    }

    st = string_create(delivered, &mail->delivery_time);
    if (st != STATUS_OK) {
        string_free(&mail->creation_time);
        string_free(&mail->tracking_number);
        address_free(&mail->recipient);
        return st;
    }

    return STATUS_OK;
}

void mail_free(Mail *mail) {
    if (mail == NULL) {
        return;
    }

    address_free(&mail->recipient);
    string_free(&mail->tracking_number);
    string_free(&mail->creation_time);
    string_free(&mail->delivery_time);

    mail->weight = 0.0;
}

status_t post_init(Post *post, const Address *office_addr) {
    if (post == NULL || office_addr == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    post->mails = NULL;
    post->mails_count = 0;
    post->current_office = NULL;

    post->current_office = (Address *)malloc(sizeof(Address));
    if (post->current_office == NULL) {
        return STATUS_ERR_MEMORY;
    }

    status_t st = address_create(post->current_office, 
                                 office_addr->city.data, 
                                 office_addr->street.data, 
                                 office_addr->house_number, 
                                 office_addr->building.data, 
                                 office_addr->apartment_number, 
                                 office_addr->postal_code.data);
    if (st != STATUS_OK) {
        free(post->current_office);
        post->current_office = NULL;
        return st;
    }

    return STATUS_OK;
}

void post_free(Post *post) {
    if (post == NULL) {
        return;
    }

    if (post->current_office != NULL) {
        address_free(post->current_office);
        free(post->current_office);
        post->current_office = NULL;
    }

    if (post->mails != NULL) {
        for (size_t i = 0; i < post->mails_count; i++) {
            mail_free(&post->mails[i]);
        }
        free(post->mails);
        post->mails = NULL;
    }

    post->mails_count = 0;
}

status_t post_add_mail(Post *post, const Mail *mail) {
    if (post == NULL || mail == NULL || mail->tracking_number.data == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    Mail *existing = NULL;
    if (post_find_by_tracking(post, mail->tracking_number.data, &existing) == STATUS_OK) {
        return STATUS_ERR_INVALID_DATA;
    }

    if (post->mails_count > SIZE_MAX - 1) {
        return STATUS_ERR_OVERFLOW;
    }

    size_t new_count = post->mails_count + 1;

    if (new_count > SIZE_MAX / sizeof(Mail)) {
        return STATUS_ERR_OVERFLOW;
    }

    Mail *new_mails = (Mail *)realloc(post->mails, new_count * sizeof(Mail));
    if (new_mails == NULL) {
        return STATUS_ERR_MEMORY;
    }

    post->mails = new_mails;
    Mail *dest = &post->mails[post->mails_count];

    status_t st = mail_create(dest, 
                              &mail->recipient, 
                              mail->weight, 
                              MAIL_WEIGHT_EPSILON,
                              mail->tracking_number.data, 
                              mail->creation_time.data, 
                              mail->delivery_time.data);

    if (st != STATUS_OK) {
        return st;
    }

    post->mails_count = new_count;
    post_sort_mails(post);
    return STATUS_OK;
}

status_t post_remove_mail(Post *post, const char *tracking_number) {
    if (post == NULL || tracking_number == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (post->mails == NULL || post->mails_count == 0) {
        return STATUS_ERR_INVALID_DATA;
    }

    size_t found_idx = SIZE_MAX;
    for (size_t i = 0; i < post->mails_count; i++) {
        if (strcmp(post->mails[i].tracking_number.data, tracking_number) == 0) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == SIZE_MAX) {
        return STATUS_ERR_INVALID_DATA;
    }

    mail_free(&post->mails[found_idx]);

    for (size_t i = found_idx; i < post->mails_count - 1; i++) {
        post->mails[i] = post->mails[i + 1];
    }

    post->mails_count--;

    if (post->mails_count == 0) {
        free(post->mails);
        post->mails = NULL;
    } else {
        Mail *new_mails = (Mail *)realloc(post->mails, post->mails_count * sizeof(Mail));
        if (new_mails != NULL) {
            post->mails = new_mails;
        }
    }

    return STATUS_OK;
}

status_t post_find_by_tracking(const Post *post, const char *tracking_number, Mail **out_mail) {
    if (post == NULL || tracking_number == NULL || out_mail == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    
    *out_mail = NULL;

    if (post->mails == NULL || post->mails_count == 0) {
        return STATUS_ERR_NOT_FOUND;
    }

    for (size_t i = 0; i < post->mails_count; i++) {
        if (strcmp(post->mails[i].tracking_number.data, tracking_number) == 0) {
            *out_mail = &post->mails[i];
            return STATUS_OK;
        }
    }

    return STATUS_ERR_NOT_FOUND;
}

static int cmp_mail(const void *a, const void *b) {
    const Mail *m1 = (const Mail *)a;
    const Mail *m2 = (const Mail *)b;

    int cmp_postal = strcmp(m1->recipient.postal_code.data, m2->recipient.postal_code.data);
    if (cmp_postal != 0) {
        return cmp_postal;
    }

    return strcmp(m1->tracking_number.data, m2->tracking_number.data);
}

void post_sort_mails(Post *post) {
    if (post == NULL || post->mails == NULL || post->mails_count < 2) {
        return;
    }

    qsort(post->mails, post->mails_count, sizeof(Mail), cmp_mail);
}

static int cmp_mail_by_time(const void *a, const void *b) {
    const Mail *m1 = *(const Mail **)a;
    const Mail *m2 = *(const Mail **)b;

    time_t t1 = parse_time(&m1->creation_time);
    time_t t2 = parse_time(&m2->creation_time);

    if (t1 < t2) return -1;
    if (t1 > t2) return 1;
    return 0;
}

status_t post_find_delivered(const Post *post, Mail ***out_mails, size_t *out_count) {
    if (post == NULL || out_mails == NULL || out_count == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    *out_mails = NULL;
    *out_count = 0;

    if (post->mails == NULL || post->mails_count == 0) {
        return STATUS_OK;
    }

    size_t count = 0;
    for (size_t i = 0; i < post->mails_count; i++) {
        if (post->mails[i].delivery_time.length > 0) {
            count++;
        }
    }

    if (count == 0) {
        return STATUS_OK;
    }

    if (count > SIZE_MAX / sizeof(Mail *)) {
        return STATUS_ERR_OVERFLOW;
    }

    Mail **mails = (Mail **)malloc(count * sizeof(Mail *));
    if (mails == NULL) {
        return STATUS_ERR_MEMORY;
    }

    size_t idx = 0;
    for (size_t i = 0; i < post->mails_count; i++) {
        if (post->mails[i].delivery_time.length > 0) {
            mails[idx] = (Mail *)&post->mails[i];
            idx++;
        }
    }

    qsort(mails, count, sizeof(Mail *), cmp_mail_by_time);

    *out_mails = mails;
    *out_count = count;
    return STATUS_OK;
}

status_t post_find_overdue(const Post *post, Mail ***out_mails, size_t *out_count) {
    if (post == NULL || out_mails == NULL || out_count == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    *out_mails = NULL;
    *out_count = 0;

    if (post->mails == NULL || post->mails_count == 0) {
        return STATUS_OK;
    }

    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return STATUS_ERR_INTERNAL;
    }
    
    const time_t deadline_seconds = MAIL_DELIVERY_DEADLINE_SECONDS; 

    size_t count = 0;
    for (size_t i = 0; i < post->mails_count; i++) {
        if (post->mails[i].delivery_time.length == 0) {
            time_t created = parse_time(&post->mails[i].creation_time);
            if (created != (time_t)-1 && now > created + deadline_seconds) {
                count++;
            }
        }
    }

    if (count == 0) {
        return STATUS_OK;
    }

    if (count > SIZE_MAX / sizeof(Mail *)) {
        return STATUS_ERR_OVERFLOW;
    }

    Mail **mails = (Mail **)malloc(count * sizeof(Mail *));
    if (mails == NULL) {
        return STATUS_ERR_MEMORY;
    }

    size_t idx = 0;
    for (size_t i = 0; i < post->mails_count; i++) {
        if (post->mails[i].delivery_time.length == 0) {
            time_t created = parse_time(&post->mails[i].creation_time);
            if (created != (time_t)-1 && now > created + deadline_seconds) {
                mails[idx] = (Mail *)&post->mails[i];
                idx++;
            }
        }
    }

    qsort(mails, count, sizeof(Mail *), cmp_mail_by_time);

    *out_mails = mails;
    *out_count = count;
    return STATUS_OK;
}

