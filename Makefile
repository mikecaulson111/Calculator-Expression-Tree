# -- Configuration --
CXX		:= g++
CXXFLAGS	:= -std=c++17 -Wall -Wextra -Wpedantic -g
TARGET		:= calc

SRCS := main.cpp calculator.cpp
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

# -- Targets --
.PHONY: all clean run

all: $(TARGET)

# Link step: object files -> executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile setp: any .cpp -> matching .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

# Pull in auto-generated header dependencies (ignore if missing)
-include $(DEPS)
