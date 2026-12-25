#include "3lab3pac.h"
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

status_t add_byte(size_t *freq, size_t *total, unsigned char byte) {
    if (freq == NULL || total == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (*total == SIZE_MAX) {
        return STATUS_ERR_OVERFLOW;
    }
    (*total)++;
    freq[byte]++;
    return STATUS_OK;
}

status_t heap_init(MinHeap *heap, size_t capacity) {
    if (heap == NULL) {
        return STATUS_ERR_ARGS;
    }
    heap->items = NULL;
    heap->size = 0;
    if (capacity == 0) {
        return STATUS_OK;
    }
    if (capacity > SIZE_MAX / sizeof(size_t)) {
        return STATUS_ERR_OVERFLOW;
    }
    heap->items = (size_t *)malloc(capacity * sizeof(size_t));
    if (heap->items == NULL) {
        return STATUS_ERR_MEMORY;
    }
    return STATUS_OK;
}

void heap_free(MinHeap *heap) {
    if (heap == NULL) {
        return;
    }
    free(heap->items);
    heap->items = NULL;
    heap->size = 0;
}

status_t heap_push(MinHeap *heap, const HuffNode *nodes, size_t index) {
    if (heap == NULL || heap->items == NULL || nodes == NULL) {
        return STATUS_ERR_ARGS;
    }
    size_t pos = heap->size;
    while (pos > 0) {
        size_t parent = (pos - 1) / 2;
        if (nodes[heap->items[parent]].weight <= nodes[index].weight) {
            break;
        }
        heap->items[pos] = heap->items[parent];
        pos = parent;
    }
    heap->items[pos] = index;
    heap->size++;
    return STATUS_OK;
}

status_t heap_pop(MinHeap *heap, const HuffNode *nodes, size_t *index) {
    if (heap == NULL || heap->items == NULL || nodes == NULL || index == NULL) {
        return STATUS_ERR_ARGS;
    }
    if (heap->size == 0) {
        return STATUS_ERR_EMPTY_HEAP;
    }
    *index = heap->items[0];
    heap->size--;
    if (heap->size == 0) {
        return STATUS_OK;
    }
    size_t last = heap->items[heap->size];
    size_t pos = 0;
    size_t child = 1;
    while (child < heap->size) {
        if (child + 1 < heap->size && nodes[heap->items[child + 1]].weight < nodes[heap->items[child]].weight) {
            child++;
        }
        if (nodes[last].weight <= nodes[heap->items[child]].weight) {
            break;
        }
        heap->items[pos] = heap->items[child];
        pos = child;
        child = 2 * pos + 1;
    }
    heap->items[pos] = last;
    return STATUS_OK;
}

status_t build_tree(const size_t *freq, HuffTree *tree) {
    if (freq == NULL || tree == NULL) {
        return STATUS_ERR_ARGS;
    }
    tree->nodes = NULL;
    tree->count = 0;
    tree->root = NO_NODE;
    size_t leaves = 0;
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        if (freq[i] > 0) {
            leaves++;
        }
    }
    if (leaves == 0) {
        return STATUS_OK;
    }
    size_t total = 2 * leaves - 1;
    if (total > SIZE_MAX / sizeof(HuffNode)) {
        return STATUS_ERR_OVERFLOW;
    }
    HuffNode *nodes = (HuffNode *)malloc(total * sizeof(HuffNode));
    if (nodes == NULL) {
        return STATUS_ERR_MEMORY;
    }
    size_t used = 0;
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        if (freq[i] > 0) {
            nodes[used].weight = freq[i];
            nodes[used].left = NO_NODE;
            nodes[used].right = NO_NODE;
            nodes[used].parent = NO_NODE;
            nodes[used].symbol = (unsigned char)i;
            used++;
        }
    }
    MinHeap heap;
    status_t status = heap_init(&heap, leaves);
    for (size_t i = 0; i < leaves && status == STATUS_OK; i++) {
        status = heap_push(&heap, nodes, i);
    }
    while (status == STATUS_OK && heap.size > 1) {
        size_t first = 0;
        size_t second = 0;
        status = heap_pop(&heap, nodes, &first);
        if (status == STATUS_OK) {
            status = heap_pop(&heap, nodes, &second);
        }
        if (status == STATUS_OK && nodes[first].weight > SIZE_MAX - nodes[second].weight) {
            status = STATUS_ERR_OVERFLOW;
        }
        if (status == STATUS_OK) {
            nodes[used].weight = nodes[first].weight + nodes[second].weight;
            nodes[used].left = first;
            nodes[used].right = second;
            nodes[used].parent = NO_NODE;
            nodes[used].symbol = 0;
            nodes[first].parent = used;
            nodes[second].parent = used;
            status = heap_push(&heap, nodes, used);
            used++;
        }
    }
    if (status == STATUS_OK) {
        tree->nodes = nodes;
        tree->count = total;
        tree->root = heap.items[0];
    } else {
        free(nodes);
    }
    heap_free(&heap);
    return status;
}

void free_tree(HuffTree *tree) {
    if (tree == NULL) {
        return;
    }
    free(tree->nodes);
    tree->nodes = NULL;
    tree->count = 0;
    tree->root = NO_NODE;
}

status_t build_codes(const HuffTree *tree, HuffCode *codes) {
    if (tree == NULL || codes == NULL) {
        return STATUS_ERR_ARGS;
    }
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        codes[i].bits = NULL;
        codes[i].length = 0;
    }
    for (size_t i = 0; i < tree->count; i++) {
        if (tree->nodes[i].left != NO_NODE) {
            continue;
        }
        size_t depth = 0;
        size_t current = i;
        while (tree->nodes[current].parent != NO_NODE) {
            depth++;
            current = tree->nodes[current].parent;
        }
        size_t length = depth;
        if (depth == 0) {
            length = 1;
        }
        char *bits = (char *)malloc((length + 1) * sizeof(char));
        if (bits == NULL) {
            free_codes(codes);
            return STATUS_ERR_MEMORY;
        }
        bits[length] = '\0';
        if (depth == 0) {
            bits[0] = '0';
        }
        size_t pos = length;
        current = i;
        while (tree->nodes[current].parent != NO_NODE) {
            size_t parent = tree->nodes[current].parent;
            pos--;
            bits[pos] = (tree->nodes[parent].left == current) ? '0' : '1';
            current = parent;
        }
        codes[tree->nodes[i].symbol].bits = bits;
        codes[tree->nodes[i].symbol].length = length;
    }
    return STATUS_OK;
}

void free_codes(HuffCode *codes) {
    if (codes == NULL) {
        return;
    }
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        free(codes[i].bits);
        codes[i].bits = NULL;
        codes[i].length = 0;
    }
}

status_t compute_stats(const size_t *freq, const HuffCode *codes, size_t total, HuffStats *stats) {
    if (freq == NULL || codes == NULL || stats == NULL) {
        return STATUS_ERR_ARGS;
    }
    size_t bits = 0;
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        if (freq[i] == 0) {
            continue;
        }
        if (codes[i].length == 0) {
            return STATUS_ERR_ARGS;
        }
        if (freq[i] > SIZE_MAX / codes[i].length) {
            return STATUS_ERR_OVERFLOW;
        }
        size_t part = freq[i] * codes[i].length;
        if (bits > SIZE_MAX - part) {
            return STATUS_ERR_OVERFLOW;
        }
        bits += part;
    }
    size_t bytes = bits / CHAR_BIT;
    if (bits % CHAR_BIT != 0) {
        bytes++;
    }
    stats->original_bytes = total;
    stats->encoded_bits = bits;
    stats->encoded_bytes = bytes;
    stats->saving_percent = 0.0;
    if (total > 0) {
        stats->saving_percent = 100.0 * (1.0 - (double)bytes / (double)total);
    }
    return STATUS_OK;
}

