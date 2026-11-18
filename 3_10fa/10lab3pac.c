#include "10lab3pac.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

static void skip_whitespace(const char **str) {
    while (**str != '\0' && isspace((unsigned char)**str)) {
        (*str)++;
    }
}

static TreeNode *create_node(const char *name, size_t len) {
    if (len > SIZE_MAX - 1) {
        return NULL;
    }

    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    if (node == NULL) {
        return NULL;
    }

    node->name = (char *)malloc(len + 1);
    if (node->name == NULL) {
        free(node);
        return NULL;
    }
    
    memcpy(node->name, name, len);
    node->name[len] = '\0';
    
    node->children = NULL;
    node->children_count = 0;
    
    return node;
}

static status_t add_child(TreeNode *parent, TreeNode *child) {
    if (parent == NULL || child == NULL) {
        return STATUS_ERR_NULL_ARG;
    }

    if (parent->children_count > SIZE_MAX - 1) {
        return STATUS_ERR_OVERFLOW;
    }
    
    size_t new_count = parent->children_count + 1;

    if (new_count > SIZE_MAX / sizeof(TreeNode *)) {
        return STATUS_ERR_OVERFLOW;
    }

    TreeNode **new_children = (TreeNode **)realloc(parent->children, new_count * sizeof(TreeNode *));
    if (new_children == NULL) {
        return STATUS_ERR_MEMORY;
    }

    parent->children = new_children;
    parent->children[parent->children_count] = child;
    parent->children_count = new_count;

    return STATUS_OK;
}

void free_tree(TreeNode *root) {
    if (root == NULL) {
        return;
    }
    
    for (size_t i = 0; i < root->children_count; i++) {
        free_tree(root->children[i]);
    }
    
    free(root->children);
    free(root->name);
    free(root);
}

status_t parse_tree(const char **str, TreeNode **out_root) {
    if (str == NULL || *str == NULL || out_root == NULL) {
        return STATUS_ERR_NULL_ARG;
    }
    *out_root = NULL;

    skip_whitespace(str);
    if (**str == '\0' || **str == ')' || **str == ',') {
        return STATUS_ERR_INVALID_DATA;
    }

    const char *name_start = *str;
    while (**str != '\0' && **str != '(' && **str != ',' && **str != ')') {
        (*str)++;
    }
    
    size_t name_len = (size_t)(*str - name_start);
    
    while (name_len > 0 && isspace((unsigned char)name_start[name_len - 1])) {
        name_len--;
    }

    if (name_len == 0) {
        return STATUS_ERR_INVALID_DATA;
    }

    TreeNode *node = create_node(name_start, name_len);
    if (node == NULL) {
        return STATUS_ERR_MEMORY;
    }

    skip_whitespace(str);

    if (**str == '(') {
        (*str)++;
        skip_whitespace(str);

        while (**str != '\0' && **str != ')') {
            TreeNode *child = NULL;
            status_t st = parse_tree(str, &child);
            
            if (st != STATUS_OK) {
                free_tree(node);
                return st;
            }
            
            st = add_child(node, child);
            if (st != STATUS_OK) {
                free_tree(child);
                free_tree(node);
                return st;
            }

            skip_whitespace(str);
            if (**str == ',') {
                (*str)++;
                skip_whitespace(str);
            } else if (**str != ')') {
                free_tree(node);
                return STATUS_ERR_INVALID_DATA;
            }
        }

        if (**str == ')') {
            (*str)++;
        } else {
            free_tree(node);
            return STATUS_ERR_INVALID_DATA;
        }
    }

    *out_root = node;
    return STATUS_OK;
}

void print_tree(FILE *file, const TreeNode *root, int depth) {
    if (root == NULL || file == NULL) {
        return;
    }

    for (int i = 0; i < depth; i++) {
        fprintf(file, "  ");
    }
    
    fprintf(file, "%s\n", root->name);

    for (size_t i = 0; i < root->children_count; i++) {
        print_tree(file, root->children[i], depth + 1);
    }
}