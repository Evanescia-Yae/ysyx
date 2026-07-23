CC := gcc
CFLAGS=-Wall -Wextra -g
BUILD_DIR := build

SRCS := $(wildcard *.c)

TARGETS := $(patsubst %.c, $(BUILD_DIR)/%, $(SRCS))

all: $(TARGETS)

$(BUILD_DIR)/%: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR):
	mkdir build

clean:
	rm -f $(BUILD_DIR)/*
