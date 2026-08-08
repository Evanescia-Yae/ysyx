CC := clang
CFLAGS = -Wall -g -D NDEBUG
BUILD_DIR := build

SPTARGETS := ex19 ex22 ex29 ex29_lib.so
OBJSRCS := object.c $(wildcard ex19*.c ex22*.c ex29_lib.c)
OBJTARGETS := $(patsubst %.c, build/%.o, $(OBJSRCS))
SRCS := $(filter-out $(OBJSRCS), $(wildcard *.c))
DRTARGETS := $(patsubst %.c, %, $(SRCS))

.PHONY: all test clean

all: $(addprefix build/, $(DRTARGETS) $(SPTARGETS))

build/ex19: $(addprefix build/, ex19_main.o ex19.o object.o) | build
	$(CC) $^ -o $@

build/ex22: $(addprefix build/, ex22_main.o ex22.o) | build
	$(CC) $^ -o $@

build/ex29_lib.so: build/ex29_lib.o | build
	$(CC) -shared -o $@ $<

build/ex29: ex29.c | build
	$(CC) $^ -ldl -o $@

build/%.o: %.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/%: %.c | build
	$(CC) $(CFLAGS) $< -o $@

build:
	mkdir build

TEST_SCRIPTS := $(wildcard ex*_test.sh)

test: $(TEST_SCRIPTS)
	for script in $(TEST_SCRIPTS); do \
		echo "Running $$script..."; \
		./$$script; \
	done

clean:
	rm -f build/*
