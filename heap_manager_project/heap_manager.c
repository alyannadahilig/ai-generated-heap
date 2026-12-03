#include "heap_manager.h"
#include <stddef.h>

typedef struct block_header {
    size_t size;
    int free;
    struct block_header *next;
} block_header_t;

static block_header_t *heap_head = NULL;
static void *heap_start = NULL;
static size_t heap_size_total = 0;

static void split_block(block_header_t *block, size_t size) {
    if (block->size >= size + sizeof(block_header_t) + 8) {
        block_header_t *new_block = (block_header_t *)((char *)(block + 1) + size);
        new_block->size = block->size - size - sizeof(block_header_t);
        new_block->free = 1;
        new_block->next = block->next;
        block->size = size;
        block->next = new_block;
    }
}

void heap_init(void *memory, size_t size) {
    heap_start = memory;
    heap_size_total = size;
    heap_head = (block_header_t *)memory;
    heap_head->size = size - sizeof(block_header_t);
    heap_head->free = 1;
    heap_head->next = NULL;
}

void *heap_alloc(size_t size) {
    block_header_t *curr = heap_head;
    while (curr) {
        if (curr->free && curr->size >= size) {
            split_block(curr, size);
            curr->free = 0;
            return (void *)(curr + 1);
        }
        curr = curr->next;
    }
    return NULL;
}

void heap_free(void *ptr) {
    if (!ptr) return;

    block_header_t *block = ((block_header_t *)ptr) - 1;
    block->free = 1;

    block_header_t *curr = heap_head;
    while (curr && curr->next) {
        if (curr->free && curr->next->free) {
            curr->size += sizeof(block_header_t) + curr->next->size;
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }
}

size_t heap_free_space(void) {
    size_t total = 0;
    block_header_t *curr = heap_head;
    while (curr) {
        if (curr->free) total += curr->size;
        curr = curr->next;
    }
    return total;
}
