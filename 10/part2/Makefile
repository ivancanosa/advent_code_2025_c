# Flags
CC        := gcc
CFLAGS    := -g -Wall -lm
BUILD_DIR := build

SOURCES        := main.c data_structures.c
HEADERS        := data_structures.h common.h
MAIN           := main

SOURCES_TESTS  := data_structures.c
TESTS          := $(SOURCES_TESTS:.c=_test)

# ensure build directory exists
$(shell mkdir -p $(BUILD_DIR))

# Main rules
all: $(BUILD_DIR)/$(MAIN)

run: $(BUILD_DIR)/$(MAIN)
	@ ./$(BUILD_DIR)/$(MAIN)

$(BUILD_DIR)/$(MAIN): $(SOURCES) $(HEADERS)
	@ $(CC) $(CFLAGS) $(SOURCES) -o $@

# Tests rules
$(BUILD_DIR)/%_test: %.c minitest.h
	@ $(CC) $(CFLAGS) -DTEST_BUILD $^ -o $@

TESTS_EXEC := $(addprefix $(BUILD_DIR)/, $(TESTS))

test: $(TESTS_EXEC)
	@for t in $(TESTS_EXEC); do \
		echo "Running $$t..."; \
		./$$t; \
	done

# Alternative targets
valgrind: $(BUILD_DIR)/$(MAIN)
	@ valgrind --leak-check=full --show-leak-kinds=all ./$(BUILD_DIR)/$(MAIN)

clean:
	@ rm -rf $(BUILD_DIR)
