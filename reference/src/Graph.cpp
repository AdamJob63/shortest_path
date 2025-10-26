#include "Graph.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

Graph::Graph(int numVertices) 
    : numVertices(numVertices), numEdges(0), adjList(numVertices) {}

void Graph::addEdge(int source, int dest, int weight) {
    adjList[source].push_back({dest, weight});
    numEdges++;
}

const std::vector<Graph::Edge>& Graph::getNeighbors(int vertex) const {
    return adjList[vertex];
}

Graph Graph::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        exit(1);
    }
    
    Graph graph;
    std::string line;
    bool initialized = false;
    
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        char type;
        iss >> type;
        
        // Comment line
        if (type == 'c') {
            continue;
        }
        
        // Problem line: p sp <vertices> <edges>
        if (type == 'p') {
            std::string sp;
            int vertices, edges;
            iss >> sp >> vertices >> edges;
            
            if (sp == "sp") {
                graph = Graph(vertices);
                initialized = true;
                std::cout << "Initialized graph with " << vertices << " vertices" << std::endl;
            }
            continue;
        }
        
        // Arc line: a <source> <target> <weight>
        if (type == 'a') {
            if (!initialized) {
                std::cerr << "Error: Arc definition before problem line" << std::endl;
                exit(1);
            }
            
            int source, target, weight;
            iss >> source >> target >> weight;
            
            // Convert to 0-indexed
            graph.addEdge(source - 1, target - 1, weight);
        }
    }
    
    file.close();
    
    if (!initialized) {
        std::cerr << "Error: No valid graph data found in file" << std::endl;
        exit(1);
    }
    
    std::cout << "Loaded graph: " << graph.numVertices << " vertices, " 
              << graph.numEdges << " edges" << std::endl;
    
    return graph;
}

void Graph::printStats() const {
    std::vector<int> degrees(numVertices);
    for (int i = 0; i < numVertices; i++) {
        degrees[i] = adjList[i].size();
    }
    
    int maxDegree = *std::max_element(degrees.begin(), degrees.end());
    double avgDegree = static_cast<double>(numEdges) / numVertices;
    
    std::cout << "Graph Statistics:" << std::endl;
    std::cout << "  Vertices: " << numVertices << std::endl;
    std::cout << "  Edges: " << numEdges << std::endl;
    std::cout << "  Average degree: " << avgDegree << std::endl;
    std::cout << "  Max degree: " << maxDegree << std::endl;
}
