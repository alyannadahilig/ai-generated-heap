#include "heap.h"

#include <assert.h>
#include <stdio.h>

static unsigned char memory[4096];

int main(void)
{
    Heap heap;

    assert(heap_init(&heap, memory, sizeof(memory)) == 0);

    void *a = heap_alloc(&heap, 128);
    void *b = heap_alloc(&heap, 256);
    void *c = heap_alloc(&heap, 512);

    assert(a);
    assert(b);
    assert(c);

    heap_free(&heap, b);

    void *d = heap_alloc(&heap, 128);

    assert(d);

    heap_free(&heap, a);
    heap_free(&heap, c);
    heap_free(&heap, d);

    printf("tests passed\n");

    return 0;
}
