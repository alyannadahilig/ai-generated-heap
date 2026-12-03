#ifndef HEAP_MANAGER_H
#define HEAP_MANAGER_H

#include <stddef.h>

void heap_init(void *memory, size_t size);
void *heap_alloc(size_t size);
void heap_free(void *ptr);
size_t heap_free_space(void);

#endif
