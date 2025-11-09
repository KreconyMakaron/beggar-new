BUILD_DIR := build
SRC_DIR := src

SRCS := $(shell find $(SRC_DIR) -name '*.cpp' | sed 's|^\./||')

OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))

CPPFLAGS := -Wall -Wextra -std=c++17 -I./src

TARGET_MAIN := main.cpp
TARGET_EXEC := beggar
TEST_MAIN := test.cpp
TEST_EXEC := tester

all: $(TARGET_EXEC)

# .cpp -> .o
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) -c $< -o $@

# main exec
$(TARGET_EXEC): $(OBJS) $(BUILD_DIR)/$(TARGET_MAIN:.cpp=.o)
	$(CXX) $(OBJS) $(BUILD_DIR)/$(TARGET_MAIN:.cpp=.o) -o $@

# test exec
$(TEST_EXEC): $(OBJS) $(BUILD_DIR)/$(TEST_MAIN:.cpp=.o)
	$(CXX) $(OBJS) $(BUILD_DIR)/$(TEST_MAIN:.cpp=.o) -o $@

test: $(TEST_EXEC)
	./$(TEST_EXEC)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(TARGET_EXEC) $(TEST_EXEC)

