#include "heap.h"

#include <stdint.h>

#define ALIGNMENT 8U

typedef struct BlockHeader
{
    size_t size;
    int free;
    struct BlockHeader *next;
    struct BlockHeader *prev;
} BlockHeader;

static size_t align_up(size_t n)
{
    return (n + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1);
}

#define HEADER_SIZE align_up(sizeof(BlockHeader))
#define MIN_SPLIT_SIZE (HEADER_SIZE + ALIGNMENT)

static void split_block(BlockHeader *b, size_t req)
{
    if (b->size <= req + MIN_SPLIT_SIZE)
    {
        return;
    }

    BlockHeader *n =
        (BlockHeader *)((uint8_t *)b + HEADER_SIZE + req);

    n->size = b->size - req - HEADER_SIZE;
    n->free = 1;
    n->next = b->next;
    n->prev = b;

    if (n->next)
    {
        n->next->prev = n;
    }

    b->next = n;
    b->size = req;
}

static void coalesce(BlockHeader *b)
{
    if (b->next && b->next->free)
    {
        BlockHeader *n = b->next;

        b->size += HEADER_SIZE + n->size;
        b->next = n->next;

        if (b->next)
        {
            b->next->prev = b;
        }
    }

    if (b->prev && b->prev->free)
    {
        BlockHeader *p = b->prev;

        p->size += HEADER_SIZE + b->size;
        p->next = b->next;

        if (p->next)
        {
            p->next->prev = p;
        }
    }
}

int heap_init(Heap *heap, void *region, size_t region_size)
{
    if (!heap || !region || region_size <= HEADER_SIZE)
    {
        return -1;
    }

    heap->region = region;
    heap->region_size = region_size;

    heap->first = (BlockHeader *)region;

    heap->first->size = region_size - HEADER_SIZE;
    heap->first->free = 1;
    heap->first->next = NULL;
    heap->first->prev = NULL;

    return 0;
}

void *heap_alloc(Heap *heap, size_t size)
{
    if (!heap || size == 0)
    {
        return NULL;
    }

    size = align_up(size);

    for (BlockHeader *c = heap->first; c; c = c->next)
    {
        if (c->free && c->size >= size)
        {
            split_block(c, size);
            c->free = 0;

            return (uint8_t *)c + HEADER_SIZE;
        }
    }

    return NULL;
}

void heap_free(Heap *heap, void *ptr)
{
    (void)heap;

    if (!ptr)
    {
        return;
    }

    BlockHeader *b =
        (BlockHeader *)((uint8_t *)ptr - HEADER_SIZE);

    b->free = 1;

    coalesce(b);
}

size_t heap_total_size(const Heap *heap)
{
    return heap ? heap->region_size : 0;
}

size_t heap_free_size(const Heap *heap)
{
    if (!heap)
    {
        return 0;
    }

    size_t total = 0;

    for (BlockHeader *c = heap->first; c; c = c->next)
    {
        if (c->free)
        {
            total += c->size;
        }
    }

    return total;
}
