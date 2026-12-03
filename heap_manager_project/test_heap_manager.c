#include "heap_manager.h"
#include <assert.h>
#include <stdio.h>

#define HEAP_SIZE 65536

static unsigned char heap_region[HEAP_SIZE];

int main(void) {
    heap_init(heap_region, HEAP_SIZE);

    void *a = heap_alloc(1024);
    void *b = heap_alloc(2048);
    void *c = heap_alloc(4096);

    assert(a);
    assert(b);
    assert(c);

    heap_free(b);
    void *d = heap_alloc(1024);
    assert(d);

    heap_free(a);
    heap_free(c);
    heap_free(d);

    printf("All tests passed. Free space: %zu bytes\n", heap_free_space());
    return 0;
}
