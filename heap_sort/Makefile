
CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGET = heap_sort_idx_general_test

SRC_DIR = src
BUILD_DIR = build

SIZE ?= 100
RUNS ?= 1

OBJS = $(BUILD_DIR)/heap_sort_idx_general.o \
       $(BUILD_DIR)/heap_sort_idx_general_test.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/heap_sort_idx_general.o: $(SRC_DIR)/heap_sort_idx_general.c $(SRC_DIR)/heap_sort_idx_general.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/heap_sort_idx_general_test.o: $(SRC_DIR)/heap_sort_idx_general_test.c $(SRC_DIR)/heap_sort_idx_general.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	time ./$(TARGET) $(SIZE) $(RUNS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all run clean
