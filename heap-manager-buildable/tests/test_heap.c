#include "heap.h"

#include <stdio.h>

#include <stddef.h>

#define TEST_HEAP_SIZE 4096

static unsigned char heap_memory[TEST_HEAP_SIZE];

static int tests_passed = 0;
static int tests_failed = 0;

static void report_result(const char *test_name, int passed)
{
    if (passed)
    {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    }
    else
    {
        printf("[FAIL] %s\n", test_name);
        tests_failed++;
    }
}

int main(void)
{
    Heap heap;

    printf("========================================\n");
    printf("Heap Manager Test Program\n");
    printf("========================================\n\n");

    /*
     * Test 1: Heap initialization
     */
    {
        int rc = heap_init(
            &heap,
            heap_memory,
            sizeof(heap_memory));

        report_result(
            "Heap initialization",
            rc == 0);
    }

    /*
     * Test 2: Allocate 0 bytes
     */
    void *zero_block = heap_alloc(&heap, 0);

    report_result(
        "Allocate 0-byte block returns NULL",
        zero_block == NULL);

    /*
     * Test 3: Allocate a small block
     */
    void *block1 = heap_alloc(&heap, 64);

    report_result(
        "Allocate 64-byte block",
        block1 != NULL);

    /*
     * Test 4: Allocate a medium block
     */
    void *block2 = heap_alloc(&heap, 256);

    report_result(
        "Allocate 256-byte block",
        block2 != NULL);

    /*
     * Test 5: Allocate a large block
     */
    void *block3 = heap_alloc(&heap, 1024);

    report_result(
        "Allocate 1024-byte block",
        block3 != NULL);

    /*
     * Test 6: Verify all allocations are unique
     */
    report_result(
        "Allocated pointers are unique",
        block1 != block2 &&
        block1 != block3 &&
        block2 != block3);

    /*
    * Test 7: Free a block
    */
    size_t free_before_free = heap_free_size(&heap);

    heap_free(&heap, block2);

    size_t free_after_free = heap_free_size(&heap);

    report_result(
        "Free 256-byte block",
        free_after_free > free_before_free);

    /*
     * Test 8: Allocate again after freeing
     */
    void *block4 = heap_alloc(&heap, 128);

    report_result(
        "Allocate after free",
        block4 != NULL);

    /*
    * Test 9: Free all remaining blocks
    */
    size_t free_before_cleanup = heap_free_size(&heap);

    heap_free(&heap, block1);
    heap_free(&heap, block3);
    heap_free(&heap, block4);

    size_t free_after_cleanup = heap_free_size(&heap);

    report_result(
        "Free remaining blocks",
        free_after_cleanup > free_before_cleanup);

    /*
     * Test 10: Verify heap reports free space
     */
    report_result(
        "Heap reports available free space",
        heap_free_size(&heap) > 0);

    printf("\n========================================\n");
    printf("Tests Passed: %d\n", tests_passed);
    printf("Tests Failed: %d\n", tests_failed);
    printf("========================================\n");

    if (tests_failed == 0)
    {
        printf("ALL TESTS PASSED\n");
        return 0;
    }

    printf("ONE OR MORE TESTS FAILED\n");
    return 1;
}
