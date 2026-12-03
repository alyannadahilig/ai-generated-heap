I noticed that heap_free() checks if the pointer is NULL but doesn't check if the heap itself is NULL. Can you add a check for that without changing anything else in the heap manager?

I noticed that my test program doesn't test allocating 0 bytes. Can you add a test to make sure it returns NULL when that happens? Keep everything else the same.