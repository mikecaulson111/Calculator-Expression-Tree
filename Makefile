# -- Configuration --
CXX		:= g++
SRC_DIR         := src
BUILD_DIR       := build
TEST_DIR        := tests
CXXFLAGS	:= -std=c++20 -Wall -Wextra -Wpedantic -g -I$(SRC_DIR)
TARGET		:= $(BUILD_DIR)/calc
TEST_BIN        := $(BUILD_DIR)/test
ASAN_BIN        := $(BUILD_DIR)/test

SRCS := main.cpp calculator.cpp matrix/matrix.cpp vectors/vectors.cpp utils.cpp
LIB_SRCS := calculator.cpp matrix/matrix.cpp vectors/vectors.cpp utils.cpp
TEST_SRCS := test_calc.cpp test_main.cpp test_matrix.cpp test_vectors.cpp


OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)
LIB_OBJS := $(LIB_SRCS:%.cpp=$(BUILD_DIR)/%.o)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD_DIR)/$(TEST_DIR)/%.o)
DEPS := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

# -- Targets --
.PHONY: all clean run test

all: $(TARGET)

# Link step: object files -> executable
$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile setp: any .cpp -> matching .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/$(TEST_DIR)/%.o: $(TEST_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST_BIN): $(LIB_OBJS) $(TEST_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

run: $(TARGET)
	./$(TARGET)

clean:
	#rm -f $(OBJS) $(DEPS) $(TARGET)
	rm -rf $(BUILD_DIR)

test: $(TEST_BIN)
	./$(TEST_BIN)

#test-asan:
#	@mkdir -p $(BUILD_DIR)
#	$(CXX) -std=c++17 -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
#		-I$(SRC_DIR) $(SRC_DIR)/calculator.cpp $(TEST_DIR)/test_calc.cpp -o $(ASAN_BIN)
#	./$(ASAN_BIN)

# Pull in auto-generated header dependencies (ignore if missing)
-include $(DEPS)
