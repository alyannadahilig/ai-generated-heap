CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -O2
all: heap_demo
heap_demo: main.o heap.o
	$(CC) $(CFLAGS) -o $@ $^
clean:
	rm -f *.o heap_demo
