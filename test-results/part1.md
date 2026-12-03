First run:

alyannadahilig@MacBook-Air heap-manager-buildable % make
gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/heap.c tests/test_heap.c -o test_heap
src/heap.c:22:8: error: redefinition of 'Heap'
   22 | struct Heap
      |        ^
include/heap.h:12:16: note: previous definition is here
   12 | typedef struct Heap {
      |                ^
src/heap.c:193:2: error: no newline at end of file [-Werror,-Wnewline-eof]
  193 | }
      |  ^
2 errors generated.
tests/test_heap.c:43:2: error: no newline at end of file [-Werror,-Wnewline-eof]
   43 | }
      |  ^
1 error generated.
make: *** [test_heap] Error 1

After fixes:

alyannadahilig@MacBook-Air heap-manager-buildable % make clean
rm -f test_heap
alyannadahilig@MacBook-Air heap-manager-buildable % make
gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/heap.c tests/test_heap.c -o test_heap
alyannadahilig@MacBook-Air heap-manager-buildable % ./test_heap
tests passed
alyannadahilig@MacBook-Air heap-manager-buildable % 