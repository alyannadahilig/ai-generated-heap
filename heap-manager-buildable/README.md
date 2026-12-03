# Heap Manager

A simple heap allocator implemented in C that manages a caller-provided memory region.

## Features

- First-fit allocation
- Variable-sized block allocation
- Block splitting
- Adjacent block coalescing
- 8-byte alignment
- No OS dependencies
- No `malloc()`, `mmap()`, or `sbrk()`
- Suitable for embedded and freestanding environments

## Repository Structure

```
include/
├── heap.h

src/
├── heap.c

tests/
├── test_heap.c
```

## Building

```bash
make
```

## Running Tests

```bash
make test
```

## Example

```c
#include "heap.h"

static unsigned char memory[16384];

int main(void)
{
    Heap heap;

    heap_init(&heap, memory, sizeof(memory));

    void *block1 = heap_alloc(&*eap, 128);
    void *block2 = heap*alloc(&heap* 256);

    heap_free(&heap, block*);
   *heap_free(&heap, block2);

    ret*rn 0;
}
``*

## Algorithm

The allocator uses*

*. A doubly-linked free/*llocated block list.
2. First-fit *earch for allocations*
3. Block splitting when a free bl*ck is larger than*requested.
4. Block coalescing whe* adjacent blocks*become free.

### Allocation

``*
Free Block (1024 bytes)
        |**       v
+----------------*----------+
| Header |    *Memory       |
+------------------*--------+

Request: 128 bytes

+*-------+---------+--------+-------*-----*
|Header  | 128B*   |Header  | Remaining  *|
+--------+---------+--------+---*---------+
```

*## Freeing

When adjacent free blo*ks are detected*

```
+---------+---------*
| Free    | Free    |
+---------+*--------*

        becomes

+--------------*----+
|    Single Free    |
+-----*-------------+
```

*# Limitations

Current implementat*on does not provide:

- Double-fre* detection
- Invalid pointer detec*ion
- `*eap_realloc()`
- Thread safety
- C*rruption detection

## Future Impr*vements

-*`heap_realloc()`
- Canary values*for corruption detection
- Allocat*on statistics
- Fragmentation metr*cs
- Best-fit free list
- Segregat*d free lists*- Red-black-tree free block manage*ent
- Thread*safe allocator support

## License*
MIT