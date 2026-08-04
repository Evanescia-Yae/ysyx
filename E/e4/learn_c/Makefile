CC := clang
CFLAGS = -Wall -g -D NDEBUG
BUILD_DIR := build

SPTARGETS := ex19 ex22 ex29 ex29_lib.so
OBJSRCS := object.c $(wildcard ex19*.c ex22*.c ex29_lib.c)
OBJTARGETS := $(patsubst %.c, $(BUILD_DIR)/%.o, $(OBJSRCS))
SRCS := $(filter-out $(OBJSRCS), $(wildcard *.c))
DRTARGETS := $(patsubst %.c, %, $(SRCS))

.PHONY: all test clean

all: $(addprefix $(BUILD_DIR)/, $(DRTARGETS) $(SPTARGETS))

$(BUILD_DIR)/ex19: $(addprefix $(BUILD_DIR)/, ex19_main.o ex19.o object.o) | $(BUILD_DIR)
	$(CC) $^ -o $@

$(BUILD_DIR)/ex22: $(addprefix $(BUILD_DIR)/, ex22_main.o ex22.o) | $(BUILD_DIR)
	$(CC) $^ -o $@

$(BUILD_DIR)/ex29_lib.so: $(BUILD_DIR)/ex29_lib.o | $(BUILD_DIR)
	$(CC) -shared -o $@ $<

$(BUILD_DIR)/ex29: ex29.c | $(BUILD_DIR)
	$(CC) $^ -ldl -o $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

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
