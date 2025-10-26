#include "Graph.h"
#include "Dijkstra.h"
#include "Utils.h"
#include <iostream>
#include <string>

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " <graph_file> [heap_type] [source] [target]" << std::endl;
    std::cout << std::endl;
    std::cout << "Arguments:" << std::endl;
    std::cout << "  graph_file  - Path to DIMACS format graph file" << std::endl;
    std::cout << "  heap_type   - Type of heap: fibonacci (default), binary, or pairing" << std::endl;
    std::cout << "  source      - Source vertex (0-indexed)" << std::endl;
    std::cout << "  target      - Target vertex (0-indexed)" << std::endl;
    std::cout << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  " << programName << " data/USA-road-d.NY.gr" << std::endl;
    std::cout << "  " << programName << " data/USA-road-d.NY.gr fibonacci" << std::endl;
    std::cout << "  " << programName << " data/USA-road-d.NY.gr binary 0 100" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string graphFile = argv[1];
    HeapType heapType = HeapType::FIBONACCI;
    int source = -1;
    int target = -1;
    
    // Parse heap type
    if (argc >= 3) {
        heapType = Dijkstra::stringToHeapType(argv[2]);
    }
    
    // Parse source and target
    if (argc >= 4) {
        source = std::stoi(argv[3]);
    }
    if (argc >= 5) {
        target = std::stoi(argv[4]);
    }
    
    // Load graph
    Utils::printHeader("Loading Graph");
    Graph graph = Graph::readFromFile(graphFile);
    graph.printStats();
    std::cout << std::endl;
    
    // Run Dijkstra's algorithm
    Utils::printHeader("Running Dijkstra's Algorithm");
    std::cout << "Heap type: " << Dijkstra::heapTypeToString(heapType) << std::endl;
    
    if (source == -1 || target == -1) {
        // Use random queries for demonstration
        std::cout << "No source/target specified, running with random queries..." << std::endl;
        auto queries = Utils::generateRandomQueries(graph.getNumVertices(), 10);
        
        for (size_t i = 0; i < queries.size(); i++) {
            source = queries[i].first;
            target = queries[i].second;
            
            Utils::Timer timer;
            DijkstraResult result = Dijkstra::shortestPath(graph, source, heapType, target);
            long long elapsed = timer.elapsedNanoseconds();
            
            int distance = result.getDistance(target);
            std::cout << "\nQuery " << (i + 1) << ": " << source << " -> " << target << std::endl;
            
            if (distance == DijkstraResult::INF) {
                std::cout << "  No path exists" << std::endl;
            } else {
                std::cout << "  Distance: " << Utils::formatNumber(distance) << std::endl;
                auto path = result.getPath(target);
                std::cout << "  Path length: " << path.size() << " vertices" << std::endl;
            }
            
            std::cout << "  Time: " << Utils::formatTime(elapsed) << std::endl;
        }
    } else {
        // Single query
        std::cout << "Source: " << source << std::endl;
        std::cout << "Target: " << target << std::endl;
        std::cout << std::endl;
        
        Utils::Timer timer;
        DijkstraResult result = Dijkstra::shortestPath(graph, source, heapType, target);
        long long elapsed = timer.elapsedNanoseconds();
        
        int distance = result.getDistance(target);
        
        if (distance == DijkstraResult::INF) {
            std::cout << "No path exists from " << source << " to " << target << std::endl;
        } else {
            std::cout << "Shortest distance: " << Utils::formatNumber(distance) << std::endl;
            
            auto path = result.getPath(target);
            std::cout << "Path length: " << path.size() << " vertices" << std::endl;
            
            if (path.size() <= 20) {
                std::cout << "Path: ";
                for (size_t i = 0; i < path.size(); i++) {
                    std::cout << path[i];
                    if (i < path.size() - 1) std::cout << " -> ";
                }
                std::cout << std::endl;
            }
        }
        
        std::cout << "\nExecution time: " << Utils::formatTime(elapsed) << std::endl;
    }
    
    std::cout << std::endl;
    Utils::printSeparator();
    
    return 0;
}
