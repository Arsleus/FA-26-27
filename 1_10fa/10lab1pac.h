#ifndef LAB10_LAB1PAC_H
#define LAB10_LAB1PAC_H

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_INVALID_DATA,
    STATUS_ERR_MEMORY,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_NO_INPUT
} status_t;

status_t read_base(int *out_base);
status_t read_token(char **out_token);
int is_stop(const char *text);
status_t validate_number(const char *number, int base);
status_t normalize_number(const char *number, char **out_result);
status_t abs_compare_base(const char *left, const char *right, int *out_comparison);
status_t add_base(const char *left, const char *right, int base, char **out_result);
status_t convert_base(const char *number, int source_base, int target_base, char **out_result);

#endif