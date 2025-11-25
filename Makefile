# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude

# Output executable name
TARGET = emergency_system

# Source files
SRCS = src/main.cpp src/Graph.cpp src/Hospital.cpp

# Object files (same names but .o)
OBJS = $(SRCS:.cpp=.o)

# Default rule
all: $(TARGET)

# Link objects into executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile each .cpp into .o
src/%.o: src/%.cpp include/Graph.h include/Hospital.h include/PriorityQueue.hpp include/pairing_heap.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Remove build files
clean:
	rm -f src/*.o $(TARGET)

# PHONY targets (not real files)
.PHONY: clean all