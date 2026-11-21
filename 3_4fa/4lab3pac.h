#ifndef LAB4_PAC3_H
#define LAB4_PAC3_H
#define MAIL_WEIGHT_EPSILON (1e-9)
#include <stddef.h>
#include <stdio.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_MEMORY,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_INVALID_DATA,
    STATUS_ERR_NOT_FOUND,
    STATUS_ERR_INTERNAL
} status_t;

typedef struct {
    char *data;
    int length;
} String;

typedef struct {
    String city;
    String street;
    unsigned int house_number;
    String building;
    unsigned int apartment_number;
    String postal_code;
} Address;

typedef struct {
    Address recipient;
    double weight;
    String tracking_number;
    String creation_time;
    String delivery_time;
} Mail;

typedef struct {
    Address *current_office;
    Mail *mails;
    size_t mails_count;
} Post;

status_t string_create(const char *src, String *out_str);
void string_free(String *str);
status_t string_compare(const String *s1, const String *s2, int *out_cmp);
status_t string_equals(const String *s1, const String *s2, int *out_eq);
status_t string_copy(String *dest, const String *src);
status_t string_copy_new(const String *src, String **out_str);
status_t string_concat(String *dest, const String *src);

status_t address_create(Address *addr, const char *city, const char *street, unsigned int house, const char *building, unsigned int apt, const char *postal);
void address_free(Address *addr);
status_t mail_create(Mail *mail, const Address *recipient, double weight, double epsilon, const char *tracking, const char *created, const char *delivered);
void mail_free(Mail *mail);
status_t post_init(Post *post, const Address *office_addr);
void post_free(Post *post);
status_t post_add_mail(Post *post, const Mail *mail);
status_t post_remove_mail(Post *post, const char *tracking_number);
status_t post_find_by_tracking(const Post *post, const char *tracking_number, Mail **out_mail);
void post_sort_mails(Post *post);
status_t post_find_delivered(const Post *post, Mail ***out_mails, size_t *out_count);
status_t post_find_overdue(const Post *post, Mail ***out_mails, size_t *out_count);

#endif