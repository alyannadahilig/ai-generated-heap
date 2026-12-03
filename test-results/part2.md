alyannadahilig@MacBook-Air heap-manager-buildable % make
gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/heap.c tests/test_heap.c -o test_heap
alyannadahilig@MacBook-Air heap-manager-buildable % ./test_heap
========================================
Heap Manager Test Program
========================================

[PASS] Heap initialization
[PASS] Allocate 64-byte block
[PASS] Allocate 256-byte block
[PASS] Allocate 1024-byte block
[PASS] Allocated pointers are unique
[PASS] Free 256-byte block
[PASS] Allocate after free
[PASS] Free remaining blocks
[PASS] Heap reports available free space

========================================
Tests Passed: 9
Tests Failed: 0
========================================
ALL TESTS PASSED

