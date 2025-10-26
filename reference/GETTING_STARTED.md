# Getting Started Guide

## Quick Start

### 1. Build the Project
```bash
make          # Build main executable
make benchmark # Build benchmark program
```

### 2. Run with Test Data
```bash
# Run with the test graph
./dijkstra data/test_graph.gr fibonacci 0 4

# Expected output:
# Source: 0, Target: 4
# Shortest distance: 20
# Path: 0 -> 2 -> 3 -> 4
```

### 3. Download Real Data
Download USA road network data from:
http://www.dis.uniroma1.it/challenge9/download.shtml

Recommended starting datasets:
- **USA-road-d.NY.gr** - New York (264,346 vertices, 733,846 edges)
- **USA-road-d.BAY.gr** - San Francisco Bay Area (321,270 vertices, 800,172 edges)
- **USA-road-d.COL.gr** - Colorado (435,666 vertices, 1,057,066 edges)

Place downloaded files in the `data/` directory.

### 4. Run Benchmarks
```bash
# Run benchmark with 1000 queries
./benchmark data/USA-road-d.NY.gr 1000

# Results will be saved to results/benchmark_results.csv
```

## Command Line Examples

### Single Query
```bash
./dijkstra data/test_graph.gr fibonacci 0 4
./dijkstra data/test_graph.gr binary 0 4
./dijkstra data/test_graph.gr pairing 0 4
```

### Multiple Random Queries
```bash
./dijkstra data/test_graph.gr fibonacci
./dijkstra data/USA-road-d.NY.gr binary
```

### Performance Benchmarking
```bash
./benchmark data/USA-road-d.NY.gr 1000
./benchmark data/USA-road-d.BAY.gr 2000
```

## Understanding the Output

### dijkstra Output
```
================================================================================
Loading Graph
================================================================================
Initialized graph with 6 vertices
Loaded graph: 6 vertices, 9 edges
Graph Statistics:
  Vertices: 6
  Edges: 9
  Average degree: 1.5
  Max degree: 3

================================================================================
Running Dijkstra's Algorithm
================================================================================
Heap type: Fibonacci Heap
Source: 0
Target: 4

Shortest distance: 20
Path length: 4 vertices
Path: 0 -> 2 -> 3 -> 4

Execution time: 12.34 μs

================================================================================
```

### benchmark Output
```
================================================================================
Benchmark Results
================================================================================
Heap Type           Queries   Total Time      Avg Time      Min Time      Max Time
--------------------------------------------------------------------------------
Fibonacci Heap         1000        5.23 s      5.23 ms      3.45 ms      8.91 ms
Binary Heap            1000        4.87 s      4.87 ms      3.12 ms      7.65 ms
Pairing Heap           1000        5.01 s      5.01 ms      3.29 ms      8.02 ms

Speedup relative to Fibonacci Heap:
  Fibonacci Heap      : 1.00x
  Binary Heap         : 1.07x
  Pairing Heap        : 1.04x

Results saved to results/benchmark_results.csv
```

## Troubleshooting

### Compilation Errors
If you encounter compilation errors:
```bash
make clean
make
```

Required: C++11 or later, g++ or clang++

### File Not Found
Ensure graph files are in the `data/` directory:
```bash
ls data/
```

### Permission Denied
Make executables runnable:
```bash
chmod +x dijkstra benchmark
```

## Advanced Usage

### Building with Debug Symbols
```bash
make debug
```

### Running with Different Optimizations
Edit the Makefile `CXXFLAGS` line to change optimization levels:
- `-O0`: No optimization (debug)
- `-O2`: Moderate optimization
- `-O3`: Maximum optimization (default)

### Memory Profiling
Use valgrind to check for memory leaks:
```bash
valgrind --leak-check=full ./dijkstra data/test_graph.gr
```

## Data Format

### DIMACS Format (.gr files)
```
c This is a comment line
c <num_vertices> vertices, <num_edges> edges
p sp <num_vertices> <num_edges>
a <source> <target> <weight>
a <source> <target> <weight>
...
```

Note: Vertices in DIMACS format are 1-indexed, but internally converted to 0-indexed.

## Results Analysis

### Viewing CSV Results
```bash
cat results/benchmark_results.csv
```

### Plotting Results
Use Python, R, or Excel to visualize the CSV results:
```python
import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('results/benchmark_results.csv')
df.plot(x='heap_type', y='avg_time_ms', kind='bar')
plt.show()
```

## Project Structure
```
P2/
├── include/           # Header files
├── src/               # Source files
├── benchmark/         # Benchmark code
├── data/              # Test data (download separately)
├── results/           # Generated results
├── report/            # Project report
├── Makefile           # Build configuration
└── README.md          # Project documentation
```

## Next Steps

1. Download real road network data
2. Run benchmarks with different graph sizes
3. Analyze results and compare heap performance
4. Generate plots for your report
5. Document findings in the report template

## Support

For questions or issues:
- Check the report template in `report/report_template.md`
- Review the inline code comments
- Refer to the DIMACS Challenge website for data format details
