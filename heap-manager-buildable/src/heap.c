#include "heap.h"

#include <stdint.h>
#include <stddef.h>

#define ALIGNMENT 8U

static size_t align_up(size_t n)
{
    return (n + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1);
}

typedef struct BlockHeader
{
    size_t size;
    int free;

    struct BlockHeader *next;
    struct BlockHeader *prev;
} BlockHeader;

struct Heap
{
    void *region;
    size_t region_size;
    BlockHeader *first;
};

#define HEADER_SIZE align_up(sizeof(BlockHeader))
#define MIN_SPLIT_SIZE (HEADER_SIZE + ALIGNMENT)

static void split_block(BlockHeader *block, size_t requested)
{
    size_t remaining;

    if (block->size <= requested + MIN_SPLIT_SIZE)
    {
        return;
    }

    remaining = block->size - requested - HEADER_SIZE;

    BlockHeader *new_block =
        (BlockHeader *)((uint8_t *)block +
                        HEADER_SIZE +
                        requested);

    new_block->size = remaining;
    new_block->free = 1;
    new_block->next = block->next;
    new_block->prev = block;

    if (new_block->next)
    {
        new_block->next->prev = new_block;
    }

    block->next = new_block;
    block->size = requested;
}

static void coalesce(BlockHeader *block)
{
    if (block->next && block->next->free)
    {
        BlockHeader *next = block->next;

        block->size += HEADER_SIZE + next->size;
        block->next = next->next;

        if (block->next)
        {
            block->next->prev = block;
        }
    }

    if (block->prev && block->prev->free)
    {
        BlockHeader *prev = block->prev;

        prev->size += HEADER_SIZE + block->size;
        prev->next = block->next;

        if (prev->next)
        {
            prev->next->prev = prev;
        }
    }
}

int heap_init(Heap *heap, void *region, size_t region_size)
{
    if (!heap || !region)
    {
        return -1;
    }

    if (region_size <= HEADER_SIZE)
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

    BlockHeader *current = heap->first;

    while (current)
    {
        if (current->free && current->size >= size)
        {
            split_block(current, size);

            current->free = 0;

            return (uint8_t *)current + HEADER_SIZE;
        }

        current = current->next;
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

    BlockHeader *block =
        (BlockHeader *)((uint8_t *)ptr - HEADER_SIZE);

    block->free = 1;

    coalesce(block);
}

size_t heap_total_size(const Heap *heap)
{
    if (!heap)
    {
        return 0;
    }

    return heap->region_size;
}

size_t heap_free_size(const Heap *heap)
{
    if (!heap)
    {
        return 0;
    }

    size_t total = 0;

    BlockHeader *current = heap->first;

    while (current)
    {
        if (current->free)
        {
            total += current->size;
        }

        current = current->next;
    }

    return total;
}