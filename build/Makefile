# TINY Language Scanner - Makefile

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

# Directories
SRC_DIR = ../source_code
TEST_DIR = ../test_input
OUT_DIR = ../outputs

# Target executable
TARGET = ../scanner.exe

# Source files
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/scan.cpp
HEADERS = $(SRC_DIR)/globals.h $(SRC_DIR)/scan.h

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo Build complete! Executable: $(TARGET)

# Compile source files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the scanner with sample input
run: $(TARGET)
	$(TARGET) $(TEST_DIR)/sample.tiny $(OUT_DIR)/output.txt

# Clean build files
clean:
	del /Q *.o $(TARGET) $(OUT_DIR)\output.txt 2>nul || exit 0

# Clean and rebuild
rebuild: clean all

# Help
help:
	@echo TINY Scanner Build System
	@echo ==========================
	@echo Available targets:
	@echo   all     - Build the scanner (default)
	@echo   run     - Build and run with sample.tiny
	@echo   clean   - Remove build files
	@echo   rebuild - Clean and rebuild
	@echo   help    - Show this help message
	@echo.
	@echo Usage:
	@echo   make
	@echo   make run
	@echo   scanner.exe input_file.tiny [output_file.txt]

.PHONY: all run clean rebuild help
