#include "Graph.h"
#include "Dijkstra.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

/**
 * @brief Benchmark program for evaluating Dijkstra's algorithm performance
 */

struct BenchmarkResult {
    std::string heapType;
    int numQueries;
    long long totalTime;  // nanoseconds
    double avgTime;       // milliseconds
    double minTime;       // milliseconds
    double maxTime;       // milliseconds
};

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " <graph_file> [num_queries]" << std::endl;
    std::cout << std::endl;
    std::cout << "Arguments:" << std::endl;
    std::cout << "  graph_file   - Path to DIMACS format graph file" << std::endl;
    std::cout << "  num_queries  - Number of random queries to run (default: 1000)" << std::endl;
    std::cout << std::endl;
    std::cout << "Example:" << std::endl;
    std::cout << "  " << programName << " data/USA-road-d.NY.gr 1000" << std::endl;
}

BenchmarkResult runBenchmark(const Graph& graph, HeapType heapType, 
                             const std::vector<Utils::QueryPair>& queries) {
    BenchmarkResult result;
    result.heapType = Dijkstra::heapTypeToString(heapType);
    result.numQueries = queries.size();
    result.totalTime = 0;
    result.minTime = 1e9;
    result.maxTime = 0;
    
    std::cout << "Running " << result.heapType << "..." << std::endl;
    
    for (size_t i = 0; i < queries.size(); i++) {
        int source = queries[i].first;
        int target = queries[i].second;
        
        Utils::Timer timer;
        DijkstraResult dijkstraResult = Dijkstra::shortestPath(graph, source, heapType, target);
        long long elapsed = timer.elapsedNanoseconds();
        
        result.totalTime += elapsed;
        double timeMs = elapsed / 1e6;
        result.minTime = std::min(result.minTime, timeMs);
        result.maxTime = std::max(result.maxTime, timeMs);
        
        if ((i + 1) % 100 == 0) {
            std::cout << "  Completed " << (i + 1) << "/" << queries.size() << " queries" << std::endl;
        }
    }
    
    result.avgTime = (result.totalTime / 1e6) / queries.size();
    
    return result;
}

void printResults(const std::vector<BenchmarkResult>& results) {
    Utils::printHeader("Benchmark Results");
    
    std::cout << std::left << std::setw(20) << "Heap Type"
              << std::right << std::setw(12) << "Queries"
              << std::setw(15) << "Total Time"
              << std::setw(15) << "Avg Time"
              << std::setw(15) << "Min Time"
              << std::setw(15) << "Max Time"
              << std::endl;
    
    Utils::printSeparator('-');
    
    for (const auto& result : results) {
        std::cout << std::left << std::setw(20) << result.heapType
                  << std::right << std::setw(12) << result.numQueries
                  << std::setw(15) << Utils::formatTime(result.totalTime)
                  << std::setw(15) << (std::to_string(result.avgTime) + " ms")
                  << std::setw(15) << (std::to_string(result.minTime) + " ms")
                  << std::setw(15) << (std::to_string(result.maxTime) + " ms")
                  << std::endl;
    }
    
    std::cout << std::endl;
    
    // Print speedup comparison
    if (results.size() > 1) {
        std::cout << "Speedup relative to " << results[0].heapType << ":" << std::endl;
        double baseTime = results[0].avgTime;
        
        for (size_t i = 0; i < results.size(); i++) {
            double speedup = baseTime / results[i].avgTime;
            std::cout << "  " << std::left << std::setw(20) << results[i].heapType 
                      << ": " << std::fixed << std::setprecision(2) << speedup << "x" << std::endl;
        }
        std::cout << std::endl;
    }
}

void saveResultsToFile(const std::vector<BenchmarkResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << " for writing" << std::endl;
        return;
    }
    
    file << "heap_type,num_queries,total_time_ns,avg_time_ms,min_time_ms,max_time_ms" << std::endl;
    
    for (const auto& result : results) {
        file << result.heapType << ","
             << result.numQueries << ","
             << result.totalTime << ","
             << result.avgTime << ","
             << result.minTime << ","
             << result.maxTime << std::endl;
    }
    
    file.close();
    std::cout << "Results saved to " << filename << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string graphFile = argv[1];
    int numQueries = 1000;
    
    if (argc >= 3) {
        numQueries = std::stoi(argv[2]);
    }
    
    // Load graph
    Utils::printHeader("Loading Graph");
    Graph graph = Graph::readFromFile(graphFile);
    graph.printStats();
    std::cout << std::endl;
    
    // Generate random queries
    Utils::printHeader("Generating Random Queries");
    std::cout << "Number of queries: " << numQueries << std::endl;
    auto queries = Utils::generateRandomQueries(graph.getNumVertices(), numQueries);
    std::cout << "Query generation complete" << std::endl;
    std::cout << std::endl;
    
    // Run benchmarks
    Utils::printHeader("Running Benchmarks");
    std::vector<BenchmarkResult> results;
    
    // Test each heap type
    results.push_back(runBenchmark(graph, HeapType::FIBONACCI, queries));
    std::cout << std::endl;
    
    results.push_back(runBenchmark(graph, HeapType::BINARY, queries));
    std::cout << std::endl;
    
    results.push_back(runBenchmark(graph, HeapType::PAIRING, queries));
    std::cout << std::endl;
    
    // Print and save results
    printResults(results);
    saveResultsToFile(results, "results/benchmark_results.csv");
    
    Utils::printSeparator();
    
    return 0;
}
