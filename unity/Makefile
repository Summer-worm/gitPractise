CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
INCLUDES = -I. -Isrc -Iunity

SRC_DIR = src
TEST_DIR = tests
UNITY_DIR = unity
BUILD_DIR = build

SRC_SOURCES = $(SRC_DIR)/credit_card_validator.c
SRC_OBJECTS = $(BUILD_DIR)/credit_card_validator.o

TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS = $(patsubst $(TEST_DIR)/%.c,$(BUILD_DIR)/%.o,$(TEST_SOURCES))

UNITY_SOURCES = $(UNITY_DIR)/unity.c
UNITY_OBJECTS = $(BUILD_DIR)/unity.o

TEST_RUNNER = $(BUILD_DIR)/test_runner

.PHONY: all
all: $(BUILD_DIR) $(TEST_RUNNER)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/unity.o: $(UNITY_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TEST_RUNNER): $(SRC_OBJECTS) $(TEST_OBJECTS) $(UNITY_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

.PHONY: test
test: $(TEST_RUNNER)
	@./$(TEST_RUNNER)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: format
format:
	@command -v clang-format >/dev/null 2>&1 || { echo "clang-format not found"; exit 1; }
	@find src tests -type f \( -name "*.c" -o -name "*.h" \) -print0 | xargs -0 clang-format -style=file -i
