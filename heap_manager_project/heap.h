#ifndef HEAP_H
#define HEAP_H
#include <stddef.h>
void heap_init(void *memory, size_t size);
void *heap_alloc(size_t size);
void heap_free(void *ptr);
void *heap_calloc(size_t count,size_t size);
#endif
