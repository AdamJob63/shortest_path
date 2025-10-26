#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <stdbool.h>
#include <limits.h>

/**
 * Dijkstra's Shortest Path Algorithm
 * This module provides graph data structures and Dijkstra's algorithm implementation
 */

/* ========== Constants ========== */

#define INF INT_MAX  // Infinity distance for unreachable vertices

/* ========== Type Definitions ========== */

/**
 * Heap type enumeration
 * Determines which heap implementation to use for Dijkstra's algorithm
 */
typedef enum {
    HEAP_TYPE_FIBONACCI,
    HEAP_TYPE_BINARY,
    HEAP_TYPE_PAIRING
} heap_type_t;

/**
 * Graph edge structure (adjacency list representation)
 */
typedef struct graph_edge {
    int to;                     // Destination vertex
    int weight;                 // Edge weight
    struct graph_edge* next;    // Next edge in adjacency list
} graph_edge_t;

/**
 * Graph structure
 * Stores a directed weighted graph using adjacency lists
 */
typedef struct {
    int num_vertices;           // Number of vertices
    int num_edges;              // Number of edges
    graph_edge_t** edges;       // Array of adjacency lists
} graph_t;

/**
 * Dijkstra algorithm result structure
 * Contains shortest path distances, predecessors, and performance metrics
 */
typedef struct {
    heap_type_t heap_type;      // Heap type used
    int source;                 // Source vertex
    int num_vertices;           // Number of vertices
    
    int* distances;             // distances[v] = shortest distance from source to v
    int* predecessors;          // predecessors[v] = previous vertex in shortest path
    
    // Performance metrics
    long long num_operations;   // Number of heap operations
    double time_ms;             // Execution time in milliseconds
} dijkstra_result_t;

/* ========== Graph Operations ========== */

/**
 * Create a new empty graph
 * 
 * @param num_vertices Number of vertices
 * @return Pointer to new graph structure (caller must free with graph_free)
 */
graph_t* graph_create(int num_vertices);

/**
 * Add a directed edge to the graph
 * 
 * @param graph Graph structure
 * @param from Source vertex (0-based index)
 * @param to Destination vertex (0-based index)
 * @param weight Edge weight (must be non-negative for Dijkstra)
 */
void graph_add_edge(graph_t* graph, int from, int to, int weight);

/**
 * Load graph from DIMACS format file
 * File format:
 *   c <comment>
 *   p sp <num_vertices> <num_edges>
 *   a <from> <to> <weight>
 * 
 * Note: DIMACS uses 1-based vertex numbering, will be converted to 0-based
 * 
 * @param filename Path to .gr file
 * @return Graph structure (NULL on error, caller must free with graph_free)
 */
graph_t* graph_load_dimacs(const char* filename);

/**
 * Free all memory used by graph
 * 
 * @param graph Graph to free
 */
void graph_free(graph_t* graph);

/**
 * Print graph statistics
 * 
 * @param graph Graph structure
 */
void graph_print_stats(const graph_t* graph);

/* ========== Dijkstra Algorithm ========== */

/**
 * Run Dijkstra's shortest path algorithm from a source vertex
 * 
 * @param graph Graph structure
 * @param source Source vertex (0-based index)
 * @param heap_type Type of heap to use (HEAP_TYPE_FIBONACCI, etc.)
 * @return Result structure (caller must free with dijkstra_result_free)
 */
dijkstra_result_t* dijkstra_run(graph_t* graph, int source, heap_type_t heap_type);

/**
 * Run Dijkstra with early termination when target is reached
 * 
 * @param graph Graph structure
 * @param source Source vertex
 * @param target Target vertex
 * @param heap_type Type of heap to use
 * @return Result structure (caller must free with dijkstra_result_free)
 */
dijkstra_result_t* dijkstra_run_single_target(graph_t* graph, int source, int target, heap_type_t heap_type);

/* ========== Result Query Functions ========== */

/**
 * Get shortest distance to a target vertex
 * 
 * @param result Dijkstra result structure
 * @param target Target vertex
 * @return Shortest distance (INF if unreachable)
 */
int dijkstra_get_distance(const dijkstra_result_t* result, int target);

/**
 * Get shortest path to a target vertex
 * Path is returned as array of vertex IDs from source to target
 * 
 * @param result Dijkstra result structure
 * @param target Target vertex
 * @param path_length Output: number of vertices in path
 * @return Array of vertex IDs (NULL if unreachable, caller must free)
 */
int* dijkstra_get_path(const dijkstra_result_t* result, int target, int* path_length);

/**
 * Check if a vertex is reachable from source
 * 
 * @param result Dijkstra result structure
 * @param target Target vertex
 * @return true if reachable, false otherwise
 */
bool dijkstra_is_reachable(const dijkstra_result_t* result, int target);

/**
 * Print result summary
 * 
 * @param result Dijkstra result structure
 */
void dijkstra_print_result(const dijkstra_result_t* result);

/**
 * Free dijkstra result structure
 * 
 * @param result Result to free
 */
void dijkstra_result_free(dijkstra_result_t* result);

/* ========== Utility Functions ========== */

/**
 * Get heap type name as string
 * 
 * @param type Heap type
 * @return Human-readable name
 */
const char* heap_type_name(heap_type_t type);

#endif // DIJKSTRA_H
