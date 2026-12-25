#ifndef LAB3_3_PAC_H
#define LAB3_3_PAC_H

#include <stddef.h>
#include <limits.h>
#include <stdint.h>

#define BYTE_VALUES ((size_t)UCHAR_MAX + 1)
#define NO_NODE SIZE_MAX

typedef enum {
    STATUS_OK,
    STATUS_ERR_ARGS,
    STATUS_ERR_FILE_OPEN,
    STATUS_ERR_FILE_READ,
    STATUS_ERR_MEMORY,
    STATUS_ERR_OVERFLOW,
    STATUS_ERR_EMPTY_HEAP
} status_t;

typedef struct {
    size_t weight;
    size_t left;
    size_t right;
    size_t parent;
    unsigned char symbol;
} HuffNode;

typedef struct {
    HuffNode *nodes;
    size_t count;
    size_t root;
} HuffTree;

typedef struct {
    size_t *items;
    size_t size;
} MinHeap;

typedef struct {
    char *bits;
    size_t length;
} HuffCode;

typedef struct {
    size_t original_bytes;
    size_t encoded_bits;
    size_t encoded_bytes;
    double saving_percent;
} HuffStats;

status_t add_byte(size_t *freq, size_t *total, unsigned char byte);
status_t heap_init(MinHeap *heap, size_t capacity);
void heap_free(MinHeap *heap);
status_t heap_push(MinHeap *heap, const HuffNode *nodes, size_t index);
status_t heap_pop(MinHeap *heap, const HuffNode *nodes, size_t *index);
status_t build_tree(const size_t *freq, HuffTree *tree);
void free_tree(HuffTree *tree);
status_t build_codes(const HuffTree *tree, HuffCode *codes);
void free_codes(HuffCode *codes);
status_t compute_stats(const size_t *freq, const HuffCode *codes, size_t total, HuffStats *stats);

#endif