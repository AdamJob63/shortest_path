#include "Dijkstra.h"
#include "FibonacciHeap.h"
#include "BinaryHeap.h"
#include "PairingHeap.h"
#include <algorithm>
#include <unordered_map>

int DijkstraResult::getDistance(int target) const {
    return distances[target];
}

std::vector<int> DijkstraResult::getPath(int target) const {
    if (distances[target] == INF) {
        return {};
    }
    
    std::vector<int> path;
    int current = target;
    
    while (current != -1) {
        path.push_back(current);
        current = predecessors[current];
    }
    
    std::reverse(path.begin(), path.end());
    return path;
}

// Dijkstra with Fibonacci Heap
static DijkstraResult dijkstraWithFibonacciHeap(
    const Graph& graph, int source, int target) {
    
    const int INF = DijkstraResult::INF;
    int n = graph.getNumVertices();
    std::vector<int> distances(n, INF);
    std::vector<int> predecessors(n, -1);
    std::vector<bool> visited(n, false);
    
    distances[source] = 0;
    
    FibonacciHeap<int> heap;
    std::unordered_map<int, FibNode<int>*> nodeMap;
    
    // Insert all vertices
    for (int v = 0; v < n; v++) {
        int dist = (v == source) ? 0 : INF;
        nodeMap[v] = heap.insert(dist, v);
    }
    
    while (!heap.isEmpty()) {
        FibNode<int>* minNode = heap.extractMin();
        if (!minNode) break;
        
        int u = minNode->value;
        delete minNode;
        
        if (visited[u]) continue;
        visited[u] = true;
        
        // Early termination
        if (target != -1 && u == target) break;
        
        // Relax edges
        for (const auto& edge : graph.getNeighbors(u)) {
            int v = edge.first;
            int weight = edge.second;
            
            if (!visited[v] && distances[u] != INF) {
                int newDist = distances[u] + weight;
                if (newDist < distances[v]) {
                    distances[v] = newDist;
                    predecessors[v] = u;
                    heap.decreaseKey(nodeMap[v], newDist);
                }
            }
        }
    }
    
    return {source, distances, predecessors};
}

// Dijkstra with Binary Heap
static DijkstraResult dijkstraWithBinaryHeap(
    const Graph& graph, int source, int target) {
    
    const int INF = DijkstraResult::INF;
    int n = graph.getNumVertices();
    std::vector<int> distances(n, INF);
    std::vector<int> predecessors(n, -1);
    std::vector<bool> visited(n, false);
    
    distances[source] = 0;
    
    BinaryHeap<int> heap;
    
    // Insert all vertices
    for (int v = 0; v < n; v++) {
        int dist = (v == source) ? 0 : INF;
        heap.insert(dist, v);
    }
    
    while (!heap.isEmpty()) {
        auto minPair = heap.extractMin();
        int u = minPair.second;
        
        if (visited[u]) continue;
        visited[u] = true;
        
        // Early termination
        if (target != -1 && u == target) break;
        
        // Relax edges
        for (const auto& edge : graph.getNeighbors(u)) {
            int v = edge.first;
            int weight = edge.second;
            
            if (!visited[v] && distances[u] != INF) {
                int newDist = distances[u] + weight;
                if (newDist < distances[v]) {
                    distances[v] = newDist;
                    predecessors[v] = u;
                    heap.decreaseKey(v, newDist);
                }
            }
        }
    }
    
    return {source, distances, predecessors};
}

// Dijkstra with Pairing Heap
static DijkstraResult dijkstraWithPairingHeap(
    const Graph& graph, int source, int target) {
    
    const int INF = DijkstraResult::INF;
    int n = graph.getNumVertices();
    std::vector<int> distances(n, INF);
    std::vector<int> predecessors(n, -1);
    std::vector<bool> visited(n, false);
    
    distances[source] = 0;
    
    PairingHeap<int> heap;
    std::unordered_map<int, PairingNode<int>*> nodeMap;
    
    // Insert all vertices
    for (int v = 0; v < n; v++) {
        int dist = (v == source) ? 0 : INF;
        nodeMap[v] = heap.insert(dist, v);
    }
    
    while (!heap.isEmpty()) {
        auto minPair = heap.extractMin();
        int u = minPair.second;
        
        if (visited[u]) continue;
        visited[u] = true;
        
        // Early termination
        if (target != -1 && u == target) break;
        
        // Relax edges
        for (const auto& edge : graph.getNeighbors(u)) {
            int v = edge.first;
            int weight = edge.second;
            
            if (!visited[v] && distances[u] != INF) {
                int newDist = distances[u] + weight;
                if (newDist < distances[v]) {
                    distances[v] = newDist;
                    predecessors[v] = u;
                    heap.decreaseKey(nodeMap[v], newDist);
                }
            }
        }
    }
    
    return {source, distances, predecessors};
}

DijkstraResult Dijkstra::shortestPath(const Graph& graph, int source, 
                                       HeapType heapType, int target) {
    switch (heapType) {
        case HeapType::FIBONACCI:
            return dijkstraWithFibonacciHeap(graph, source, target);
        case HeapType::BINARY:
            return dijkstraWithBinaryHeap(graph, source, target);
        case HeapType::PAIRING:
            return dijkstraWithPairingHeap(graph, source, target);
        default:
            return dijkstraWithFibonacciHeap(graph, source, target);
    }
}

int Dijkstra::shortestPathDistance(const Graph& graph, int source, int target,
                                  HeapType heapType) {
    DijkstraResult result = shortestPath(graph, source, heapType, target);
    return result.getDistance(target);
}

HeapType Dijkstra::stringToHeapType(const std::string& heapStr) {
    if (heapStr == "fibonacci" || heapStr == "fib") {
        return HeapType::FIBONACCI;
    } else if (heapStr == "binary" || heapStr == "bin") {
        return HeapType::BINARY;
    } else if (heapStr == "pairing" || heapStr == "pair") {
        return HeapType::PAIRING;
    }
    return HeapType::FIBONACCI;
}

std::string Dijkstra::heapTypeToString(HeapType heapType) {
    switch (heapType) {
        case HeapType::FIBONACCI: return "Fibonacci Heap";
        case HeapType::BINARY: return "Binary Heap";
        case HeapType::PAIRING: return "Pairing Heap";
        default: return "Unknown";
    }
}
