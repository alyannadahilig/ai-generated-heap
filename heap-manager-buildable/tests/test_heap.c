#include "heap.h"

#include <assert.h>
#include <stdio.h>

#define HEAP_MEMORY_SIZE 4096

typedef struct Heap Heap;

static unsigned char memory[HEAP_MEMORY_SIZE];
static Heap heap;

int main(void)
{
    int rc = heap_init(&heap, memory, sizeof(memory));

    assert(rc == 0);

    void *a = heap_alloc(&heap, 128);
    void *b = heap_alloc(&heap, 256);
    void *c = heap_alloc(&heap, 512);

    assert(a != NULL);
    assert(b != NULL);
    assert(c != NULL);

    heap_free(&heap, b);

    void *d = heap_alloc(&heap, 128);

    assert(d != NULL);

    heap_free(&heap, a);
    heap_free(&heap, c);
    heap_free(&heap, d);

    printf("heap total: %zu\n", heap_total_size(&heap));
    printf("heap free : %zu\n", heap_free_size(&heap));

    printf("tests passed\n");

    return 0;
}