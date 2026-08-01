CC := gcc
CFLAGS=-Wall -Wextra -g -D NDEBUG
BUILD_DIR := build

SRCS := $(filter-out object.c ex19.c ex19_main.c, $(wildcard *.c))

TARGETS := $(patsubst %.c, $(BUILD_DIR)/%, $(SRCS))

all: $(TARGETS) $(BUILD_DIR)/ex19

$(BUILD_DIR)/%: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/object.o: object.c object.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/ex19: ex19_main.c $(BUILD_DIR)/object.o $(BUILD_DIR)/ex19.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c ex19_main.c -o $(BUILD_DIR)/ex19_main.o
	$(CC) $(BUILD_DIR)/ex19_main.o $(BUILD_DIR)/ex19.o $(BUILD_DIR)/object.o -o $(BUILD_DIR)/ex19

$(BUILD_DIR)/ex19.o: ex19.c ex19.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c ex19.c -o $(BUILD_DIR)/ex19.o

$(BUILD_DIR):
	mkdir build

TEST_SCRIPTS := $(wildcard ex*_test.sh)

test: $(TEST_SCRIPTS)
	for script in $(TEST_SCRIPTS); do \
		echo "Running $$script..."; \
		./$$script; \
	done

clean:
	rm -f $(BUILD_DIR)/*
