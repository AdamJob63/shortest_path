#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Graph.h"
#include <vector>
#include <limits>
#include <string>

/**
 * @brief Heap type enumeration
 */
enum class HeapType {
    FIBONACCI,
    BINARY,
    PAIRING
};

/**
 * @brief Result of Dijkstra's algorithm
 */
struct DijkstraResult {
    int source;
    std::vector<int> distances;
    std::vector<int> predecessors;
    
    static constexpr int INF = std::numeric_limits<int>::max();
    
    /**
     * @brief Get shortest distance to target
     * @param target Target vertex
     * @return Distance (INF if unreachable)
     */
    int getDistance(int target) const;
    
    /**
     * @brief Get shortest path to target
     * @param target Target vertex
     * @return Vector of vertices in path (empty if unreachable)
     */
    std::vector<int> getPath(int target) const;
};

/**
 * @brief Dijkstra's shortest path algorithm with different heap implementations
 */
class Dijkstra {
public:
    static constexpr int INF = std::numeric_limits<int>::max();
    
    /**
     * @brief Compute shortest paths from source
     * @param graph The graph
     * @param source Source vertex
     * @param heapType Type of heap to use
     * @param target Optional target vertex for early termination
     * @return DijkstraResult with distances and predecessors
     */
    static DijkstraResult shortestPath(const Graph& graph, int source, 
                                       HeapType heapType = HeapType::FIBONACCI,
                                       int target = -1);
    
    /**
     * @brief Compute shortest path distance from source to target
     * @param graph The graph
     * @param source Source vertex
     * @param target Target vertex
     * @param heapType Type of heap to use
     * @return Shortest distance (INF if unreachable)
     */
    static int shortestPathDistance(const Graph& graph, int source, int target,
                                   HeapType heapType = HeapType::FIBONACCI);
    
    /**
     * @brief Convert heap type string to enum
     * @param heapStr Heap type string ("fibonacci", "binary", "pairing")
     * @return HeapType enum value
     */
    static HeapType stringToHeapType(const std::string& heapStr);
    
    /**
     * @brief Convert heap type enum to string
     * @param heapType HeapType enum value
     * @return Heap type string
     */
    static std::string heapTypeToString(HeapType heapType);

private:
    // Template methods for different heap types
    template<typename HeapT, typename NodeT>
    static DijkstraResult dijkstraWithHeap(const Graph& graph, int source, int target);
};

#endif // DIJKSTRA_H
