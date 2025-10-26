#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <utility>

/**
 * @brief Weighted directed graph for road networks
 * 
 * Uses adjacency list representation for efficient neighbor access.
 * Supports reading graphs in DIMACS format.
 */
class Graph {
public:
    using Edge = std::pair<int, int>;  // (destination, weight)
    
    /**
     * @brief Construct a new Graph object
     * @param numVertices Number of vertices in the graph
     */
    explicit Graph(int numVertices = 0);
    
    /**
     * @brief Add a directed edge to the graph
     * @param source Source vertex (0-indexed)
     * @param dest Destination vertex (0-indexed)
     * @param weight Edge weight
     */
    void addEdge(int source, int dest, int weight);
    
    /**
     * @brief Get neighbors of a vertex
     * @param vertex Vertex index
     * @return Vector of (neighbor, weight) pairs
     */
    const std::vector<Edge>& getNeighbors(int vertex) const;
    
    /**
     * @brief Get number of vertices
     * @return Number of vertices
     */
    int getNumVertices() const { return numVertices; }
    
    /**
     * @brief Get number of edges
     * @return Number of edges
     */
    int getNumEdges() const { return numEdges; }
    
    /**
     * @brief Read graph from DIMACS format file
     * @param filename Path to the graph file
     * @return Graph object
     */
    static Graph readFromFile(const std::string& filename);
    
    /**
     * @brief Print graph statistics
     */
    void printStats() const;

private:
    int numVertices;
    int numEdges;
    std::vector<std::vector<Edge>> adjList;
};

#endif // GRAPH_H
