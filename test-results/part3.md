## Heap Manager Improvement

While reviewing my heap manager, I noticed that heap_free() checks if the pointer is NULL but does not check if the heap itself is NULL.

I asked Copilot to add this check without changing the rest of the heap manager. After applying the changes, I compiled and ran the program again. All existing tests passed successfully.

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


## Test Program Improvement

I noticed that my original test program did not check what would happen if I tried to allocate 0 bytes. I asked Copilot to add a test that verifies that NULL is returned in this situation.

After applying the changes, I compiled and ran the program again. All 10 tests passed, including the newly added test.

alyannadahilig@MacBook-Air heap-manager-buildable % ./test_heap
========================================
Heap Manager Test Program
========================================

[PASS] Heap initialization
[PASS] Allocate 0-byte block returns NULL
[PASS] Allocate 64-byte block
[PASS] Allocate 256-byte block
[PASS] Allocate 1024-byte block
[PASS] Allocated pointers are unique
[PASS] Free 256-byte block
[PASS] Allocate after free
[PASS] Free remaining blocks
[PASS] Heap reports available free space

========================================
Tests Passed: 10
Tests Failed: 0
========================================
ALL TESTS PASSED