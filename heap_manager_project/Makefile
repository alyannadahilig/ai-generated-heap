CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Werror

all: test_heap_manager

test_heap_manager: heap_manager.c test_heap_manager.c
	$(CC) $(CFLAGS) heap_manager.c test_heap_manager.c -o test_heap_manager

test: test_heap_manager
	./test_heap_manager

clean:
	rm -f test_heap_manager
