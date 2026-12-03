CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -pedantic
INCLUDE := -Iinclude

SRC := src/heap.c
TEST := tests/test_heap.c

TARGET := test_heap

all: $(TARGET)

$(TARGET): $(SRC) $(TEST)
	$(CC) $(CFLAGS) $(INCLUDE) $^ -o $@

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean