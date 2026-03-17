CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g -pthread -fPIC
INCLUDES = -Isrc -Ivendor/googletest/include -Ivendor/googletest

BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
TARGET = $(BUILD_DIR)/test_runner

# GoogleTest local build dirs
GTEST_DIR = vendor/googletest
GTEST_BUILD = $(GTEST_DIR)/build
GTEST_LIB_DIR = $(GTEST_BUILD)/lib

SRC = src/credit_card_validator.cpp
TESTS_DIR = tests
TESTS = $(wildcard $(TESTS_DIR)/*.cc)
GTEST_SRC = $(GTEST_DIR)/src/gtest-all.cc
GTEST_MAIN = $(GTEST_DIR)/src/gtest_main.cc

OBJS = $(OBJ_DIR)/credit_card_validator.o \
       $(patsubst $(TESTS_DIR)/%.cc,$(OBJ_DIR)/tests_%.o,$(TESTS))

LDFLAGS = -L$(GTEST_LIB_DIR)
LDLIBS = -lgtest_main -lgtest -pthread

.PHONY: all
all: gtest $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJ_DIR): | $(BUILD_DIR)
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/credit_card_validator.o: $(SRC) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/tests_%.o: $(TESTS_DIR)/%.cc | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Build GoogleTest static and shared libraries locally
$(GTEST_BUILD):
	mkdir -p $(GTEST_BUILD)

$(GTEST_LIB_DIR): | $(GTEST_BUILD)
	mkdir -p $(GTEST_LIB_DIR)

$(GTEST_BUILD)/gtest-all.o: $(GTEST_SRC) | $(GTEST_BUILD)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(GTEST_BUILD)/gtest_main.o: $(GTEST_MAIN) | $(GTEST_BUILD)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(GTEST_LIB_DIR)/libgtest.a: $(GTEST_BUILD)/gtest-all.o | $(GTEST_LIB_DIR)
	ar rcs $@ $<

$(GTEST_LIB_DIR)/libgtest_main.a: $(GTEST_BUILD)/gtest_main.o | $(GTEST_LIB_DIR)
	ar rcs $@ $<

$(GTEST_LIB_DIR)/libgtest.so: $(GTEST_BUILD)/gtest-all.o | $(GTEST_LIB_DIR)
	$(CXX) -shared -o $@ $<

$(GTEST_LIB_DIR)/libgtest_main.so: $(GTEST_BUILD)/gtest_main.o | $(GTEST_LIB_DIR)
	$(CXX) -shared -o $@ $<

.PHONY: gtest
gtest: $(GTEST_LIB_DIR)/libgtest.a $(GTEST_LIB_DIR)/libgtest_main.a

$(TARGET): $(BUILD_DIR) $(OBJS) gtest
	$(CXX) $(CXXFLAGS) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $(TARGET)

.PHONY: test
test: $(TARGET)
	@$(TARGET)

.PHONY: clean gtest_clean
clean:
	rm -rf $(BUILD_DIR)

gtest_clean:
	rm -rf $(GTEST_BUILD)

.PHONY: format
format:
	@command -v clang-format >/dev/null 2>&1 || { echo "clang-format not found"; exit 1; }
	@find src tests -type f \( -name "*.c" -o -name "*.h" -o -name "*.cc" -o -name "*.cpp" -o -name "*.hpp" \) -print0 | xargs -0 clang-format -style=file -i
