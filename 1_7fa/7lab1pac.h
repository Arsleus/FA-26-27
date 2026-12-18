#ifndef LAB7_1PAC
#define LAB7_1PAC

#include <stdio.h>

typedef enum {
    STATUS_OK,
    STATUS_END,
    STATUS_ERR_ARGS,
    STATUS_ERR_FLAG,
    STATUS_ERR_FILE,
    STATUS_ERR_SAME_FILE,
    STATUS_ERR_MEMORY,
    STATUS_ERR_OVERFLOW
} status_t;

status_t read_lexeme(FILE *in, char **lexeme);
status_t lexeme_to_ascii_base(const char *lexeme, unsigned int base, char **result);
status_t merge_files(FILE *in1, FILE *in2, FILE *out);
status_t transform_file(FILE *in, FILE *out);

#endif