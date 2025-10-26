# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O3 -I./include
DEBUGFLAGS = -g -O0

# Directories
SRC_DIR = src
INC_DIR = include
BENCH_DIR = benchmark
OBJ_DIR = obj
BIN_DIR = .
DATA_DIR = data
RESULTS_DIR = results

# Source files
SOURCES = $(SRC_DIR)/Graph.cpp $(SRC_DIR)/Dijkstra.cpp $(SRC_DIR)/Utils.cpp
MAIN_SRC = $(SRC_DIR)/main.cpp
BENCH_SRC = $(BENCH_DIR)/benchmark.cpp

# Object files
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
MAIN_OBJ = $(OBJ_DIR)/main.o
BENCH_OBJ = $(OBJ_DIR)/benchmark.o

# Executables
MAIN_EXEC = $(BIN_DIR)/dijkstra
BENCH_EXEC = $(BIN_DIR)/bench

# Default target
all: $(MAIN_EXEC)

# Main executable
$(MAIN_EXEC): $(OBJECTS) $(MAIN_OBJ)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Built $(MAIN_EXEC)"

# Benchmark executable
bench: $(BENCH_EXEC)

$(BENCH_EXEC): $(OBJECTS) $(BENCH_OBJ)
	@mkdir -p $(BIN_DIR)
	@mkdir -p $(RESULTS_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Built $(BENCH_EXEC)"

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Compile main
$(MAIN_OBJ): $(MAIN_SRC)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Compile benchmark
$(BENCH_OBJ): $(BENCH_SRC)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Debug build
debug: CXXFLAGS += $(DEBUGFLAGS)
debug: clean all

# Clean build files
clean:
	rm -rf $(OBJ_DIR)
	rm -f $(MAIN_EXEC)
	rm -f $(BENCH_EXEC)
	@echo "Cleaned build files"

# Clean everything including results
cleanall: clean
	rm -rf $(RESULTS_DIR)/*.csv $(RESULTS_DIR)/*.png
	@echo "Cleaned all generated files"

# Create necessary directories
dirs:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR) $(DATA_DIR) $(RESULTS_DIR)

# Help target
help:
	@echo "Available targets:"
	@echo "  all        - Build main executable (default)"
	@echo "  bench      - Build benchmark executable"
	@echo "  debug      - Build with debug symbols"
	@echo "  clean      - Remove build files"
	@echo "  cleanall   - Remove build files and results"
	@echo "  dirs       - Create necessary directories"
	@echo "  help       - Show this help message"

.PHONY: all bench debug clean cleanall dirs help
