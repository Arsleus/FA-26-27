#ifndef LAB10_PAC3_H
#define LAB10_PAC3_H

#include <stddef.h>
#include <stdio.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR_MEMORY,
    STATUS_ERR_NULL_ARG,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_INVALID_DATA,
    STATUS_ERR_FILE_OPEN,
    STATUS_ERR_FILE_WRITE,
    STATUS_ERR_INTERNAL
} status_t;

typedef struct TreeNode {
    char *name;
    struct TreeNode **children;
    size_t children_count;
} TreeNode;

status_t parse_tree(const char **str, TreeNode **out_root);
void print_tree(FILE *file, const TreeNode *root, int depth);
void free_tree(TreeNode *root);

#endif