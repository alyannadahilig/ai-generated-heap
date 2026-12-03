#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BlockHeader BlockHeader;

typedef struct Heap {
    void *region;
    size_t region_size;
    BlockHeader *first;
} Heap;

int heap_init(Heap *heap, void *region, size_t region_size);
void *heap_alloc(Heap *heap, size_t size);
void heap_free(Heap *heap, void *ptr);
size_t heap_total_size(const Heap *heap);
size_t heap_free_size(const Heap *heap);

#ifdef __cplusplus
}
#endif

#endif
