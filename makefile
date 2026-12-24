CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -I./include

LIB_SRC = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)
TEST_SRC = $(wildcard test/*.c)
TEST_BINS = $(patsubst test/%.c, build/%, $(TEST_SRC))

all: $(TEST_BINS)

build/%: test/%.c $(LIB_SRC) $(HEADERS)
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ $< $(LIB_SRC)

test: $(TEST_BINS)
	@for bin in $(TEST_BINS); do echo "=== $$bin ==="; ./$$bin || exit 1; done

clean:
	rm -rf build

.PHONY: all test clean
