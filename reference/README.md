# Dijkstra's Algorithm with Different Heap Structures

## Project Overview
This project implements Dijkstra's shortest path algorithm using different heap data structures (Fibonacci Heap, Binary Heap, and Pairing Heap) in C++ and evaluates their performance on USA road networks.

## Project Requirements
- Implement Dijkstra's algorithm with at least two different heap structures (Fibonacci heap is mandatory)
- Test on USA road networks from [9th DIMACS Implementation Challenge](http://www.dis.uniroma1.it/challenge9/download.shtml)
- Evaluate performance with at least 1000 query pairs

## Data Sets
Download test data from: http://www.dis.uniroma1.it/challenge9/download.shtml

**Note**: Do not upload the actual data sets to this repository. Download them locally and place in the `data/` directory.

## Project Structure
```
P2/
├── include/               # Header files
│   ├── Graph.h           # Graph data structure
│   ├── Dijkstra.h        # Dijkstra algorithm
│   ├── FibonacciHeap.h   # Fibonacci heap
│   ├── BinaryHeap.h      # Binary heap
│   ├── PairingHeap.h     # Pairing heap
│   └── Utils.h           # Utility functions
├── src/                   # Source files
│   ├── Graph.cpp
│   ├── Dijkstra.cpp
│   ├── Utils.cpp
│   └── main.cpp          # Main program
├── benchmark/             # Performance testing
│   └── benchmark.cpp     # Benchmark program
├── data/                  # Data directory (not tracked)
├── results/               # Results and plots
├── report/                # Project report
├── Makefile              # Build configuration
└── README.md
```

## Build Instructions
```bash
# Build the project
make

# Build benchmark
make bench

# Clean build files
make clean
```

## Usage
```bash
# Run with default settings
./dijkstra data/USA-road-d.NY.gr

# Run benchmark tests
./bench data/USA-road-d.NY.gr 1000

# Specify heap type and specific source/target
./dijkstra data/test_graph.gr fibonacci 0 4
./dijkstra data/test_graph.gr binary 1 5
./dijkstra data/test_graph.gr pairing 2 3

# Test with included test graph
./dijkstra data/test_graph.gr fibonacci 0 4
```

## Implementation Details

### Heap Implementations
1. **Fibonacci Heap**
   - O(1) amortized insert and decrease-key
   - O(log n) amortized extract-min
   - Best theoretical performance

2. **Binary Heap**
   - O(log n) insert and decrease-key
   - O(log n) extract-min
   - Simple and cache-friendly

3. **Pairing Heap**
   - O(1) insert
   - O(log n) amortized decrease-key and extract-min
   - Good practical performance

### Graph Format
DIMACS format:
- `c <comment>` - Comment line
- `p sp <vertices> <edges>` - Problem line
- `a <source> <target> <weight>` - Arc (edge) definition

## Compilation Requirements
- C++11 or later
- g++ or clang++
- Standard Template Library (STL)

## Results
Performance results and plots will be generated in the `results/` directory after running benchmarks.
