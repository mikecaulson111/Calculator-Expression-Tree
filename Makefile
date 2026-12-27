# -- Configuration --
CXX		:= g++
CXXFLAGS	:= -std=c++17 -Wall -Wextra -Wpedantic -g
SRC_DIR         := src
BUILD_DIR       := build
TARGET		:= $(BUILD_DIR)/calc

SRCS := main.cpp calculator.cpp
OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# -- Targets --
.PHONY: all clean run

all: $(TARGET)

# Link step: object files -> executable
$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile setp: any .cpp -> matching .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	#rm -f $(OBJS) $(DEPS) $(TARGET)
	rm -rf $(BUILD_DIR)

# Pull in auto-generated header dependencies (ignore if missing)
-include $(DEPS)
