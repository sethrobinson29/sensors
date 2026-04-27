CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -pthread
INCLUDES = -Iinclude

ifeq ($(OS),Windows_NT)
    LDFLAGS = -lws2_32
else
    LDFLAGS =
endif

SRC_DIR   = src
BUILD_DIR = build
BIN_DIR   = bin
TARGET    = $(BIN_DIR)/sensors

# Find all .cpp files in src/
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
# Generate corresponding .o paths in build/
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SOURCES))

# Default target
all: dirs $(TARGET)

# Link
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Compile each .cpp to .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Create output directories if they don't exist
dirs:
	@mkdir -p $(BUILD_DIR) $(BIN_DIR)

# Remove all build artifacts
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean dirs