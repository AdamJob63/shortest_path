#include "../include/dijkstra.h"
#include "../include/fib_heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * Dijkstra's Algorithm Implementation
 * Uses pluggable heap implementations via fib_heap interface
 */

/**
 * Dijkstra's Shortest Path Algorithm
 * 
 * @param g Graph structure
 * @param source Source vertex (0-based index)
 * @param type Heap type (HEAP_TYPE_FIBONACCI, etc.)
 * @return Result structure containing distances and predecessors
 */
dijkstra_result_t* dijkstra_run(graph_t* g, int source, heap_type_t type){
    int n = g->num_vertices;
    
    // === Step 1: Initialize data structures ===
    int* distances = malloc(n * sizeof(int));
    int* predecessors = malloc(n * sizeof(int));
    fib_node** node_map = malloc(n * sizeof(fib_node*));
    
    // Initialize arrays
    for (int v = 0; v < n; v++) {
        distances[v] = (v == source) ? 0 : INT_MAX;
        predecessors[v] = -1;  // No predecessor initially
    }
    
    // === Step 2: Create heap with all vertices ===
    fib_node* heap = fib_init_dijkstra(n, source, node_map);
    
    // === Step 3: Main Dijkstra loop ===
    long long ops = 0;  // Count operations for analysis
    
    while (!fib_is_empty(heap)) {
        // Extract minimum distance vertex
        int u, dist_u;
        heap = fib_extract_min(heap, &u, &dist_u);
        ops++;  // Count extract_min operation
        
        if (u == -1) break;  // Heap is empty
        
        // Optimization: Skip outdated nodes
        if (dist_u > distances[u]) {
            continue;  // This node was already processed with shorter distance
        }
        
        // === Step 4: Relax all edges from u ===
        for (graph_edge_t* e = g->edges[u]; e != NULL; e = e->next) {
            int v = e->to;
            int weight = e->weight;
            
            // Check for overflow (u unreachable)
            if (distances[u] == INT_MAX) {
                continue;
            }
            
            // Calculate new distance through u
            int new_dist = distances[u] + weight;
            
            // Relaxation: Update if shorter path found
            if (new_dist < distances[v]) {
                distances[v] = new_dist;
                predecessors[v] = u;  // Record predecessor for path reconstruction
                
                // Update priority in heap
                heap = fib_decrease_key(heap, node_map[v], new_dist);
                ops++;  // Count decrease_key operation
            }
        }
    }
    
    // === Step 5: Build result structure ===
    dijkstra_result_t* res = malloc(sizeof(dijkstra_result_t));
    res->heap_type = type;
    res->source = source;
    res->num_vertices = n;
    res->distances = distances;
    res->predecessors = predecessors;
    res->num_operations = ops;
    // res->time_ms should be set by caller
    
    // === Step 6: Cleanup ===
    fib_destroy(heap);
    free(node_map);
    
    return res;
}

/**
 * Create a new graph
 * 
 * @param num_vertices Number of vertices
 * @return Pointer to new graph structure
 */
graph_t* graph_create(int num_vertices){
    graph_t* g = malloc(sizeof(graph_t));
    g->num_vertices = num_vertices;
    g->num_edges = 0;
    
    // Allocate adjacency list array
    g->edges = malloc(num_vertices * sizeof(graph_edge_t*));
    
    // Initialize all adjacency lists to NULL
    for (int i = 0; i < num_vertices; i++) {
        g->edges[i] = NULL;
    }
    
    return g;
}

/**
 * Add a directed edge to the graph
 * 
 * @param g Graph structure
 * @param from Source vertex (0-based)
 * @param to Destination vertex (0-based)
 * @param weight Edge weight
 */
void graph_add_edge(graph_t* g, int from, int to, int weight){
    // Validate inputs
    if (from < 0 || from >= g->num_vertices || 
        to < 0 || to >= g->num_vertices) {
        return;  // Invalid vertex
    }
    
    // Create new edge node
    graph_edge_t* new_edge = malloc(sizeof(graph_edge_t));
    new_edge->to = to;
    new_edge->weight = weight;
    
    // Insert at head of adjacency list (O(1))
    new_edge->next = g->edges[from];
    g->edges[from] = new_edge;
    
    g->num_edges++;
}

/**
 * Free all memory used by graph
 * 
 * @param g Graph to free
 */
void graph_free(graph_t* g){
    if (g == NULL) return;
    
    // Free all adjacency lists
    for (int i = 0; i < g->num_vertices; i++) {
        graph_edge_t* current = g->edges[i];
        while (current != NULL) {
            graph_edge_t* next = current->next;
            free(current);
            current = next;
        }
    }
    
    // Free the edges array
    free(g->edges);
    
    // Free the graph structure
    free(g);
}

/**
 * Print graph statistics
 */
void graph_print_stats(const graph_t* graph){
    if (graph == NULL) {
        printf("Graph is NULL\n");
        return;
    }
    
    printf("Graph Statistics:\n");
    printf("  Vertices: %d\n", graph->num_vertices);
    printf("  Edges: %d\n", graph->num_edges);
    printf("  Avg degree: %.2f\n", 
           graph->num_vertices > 0 ? 
           (double)graph->num_edges / graph->num_vertices : 0.0);
}

/**
 * Load graph from DIMACS format file
 * 
 * DIMACS format:
 *   c <comment>                    - Comment lines (ignored)
 *   p sp <num_vertices> <num_edges> - Problem line (required, only one)
 *   a <from> <to> <weight>         - Arc/edge definition
 * 
 * Note: DIMACS uses 1-based vertex numbering, this function converts to 0-based
 * 
 * @param filename Path to .gr file
 * @return Graph structure (NULL on error)
 */
graph_t* graph_load_dimacs(const char* filename){
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        return NULL;
    }
    
    graph_t* graph = NULL;
    char line[256];
    int line_num = 0;
    int edges_read = 0;
    int expected_edges = 0;
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;
        
        // Skip empty lines
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        
        // Parse based on first character
        switch (line[0]) {
            case 'c': {
                // Comment line - ignore
                break;
            }
            
            case 'p': {
                // Problem line: p sp <num_vertices> <num_edges>
                char problem_type[10];
                char format[10];
                int num_vertices, num_edges;
                
                int parsed = sscanf(line, "%s %s %d %d", 
                                   problem_type, format, &num_vertices, &num_edges);
                
                if (parsed != 4) {
                    fprintf(stderr, "Error: Invalid problem line at line %d\n", line_num);
                    if (graph) graph_free(graph);
                    fclose(fp);
                    return NULL;
                }
                
                if (strcmp(problem_type, "p") != 0 || strcmp(format, "sp") != 0) {
                    fprintf(stderr, "Error: Expected 'p sp' format at line %d\n", line_num);
                    if (graph) graph_free(graph);
                    fclose(fp);
                    return NULL;
                }
                
                if (graph != NULL) {
                    fprintf(stderr, "Warning: Multiple problem lines, using first one\n");
                    break;
                }
                
                // Create graph
                graph = graph_create(num_vertices);
                if (graph == NULL) {
                    fprintf(stderr, "Error: Failed to create graph\n");
                    fclose(fp);
                    return NULL;
                }
                
                expected_edges = num_edges;
                printf("Loading graph: %d vertices, %d edges\n", num_vertices, num_edges);
                break;
            }
            
            case 'a': {
                // Arc line: a <from> <to> <weight>
                if (graph == NULL) {
                    fprintf(stderr, "Error: Arc definition before problem line at line %d\n", line_num);
                    fclose(fp);
                    return NULL;
                }
                
                int from, to, weight;
                int parsed = sscanf(line, "a %d %d %d", &from, &to, &weight);
                
                if (parsed != 3) {
                    fprintf(stderr, "Error: Invalid arc line at line %d\n", line_num);
                    graph_free(graph);
                    fclose(fp);
                    return NULL;
                }
                
                // Convert from 1-based to 0-based indexing
                from--;
                to--;
                
                // Validate vertex indices
                if (from < 0 || from >= graph->num_vertices ||
                    to < 0 || to >= graph->num_vertices) {
                    fprintf(stderr, "Error: Invalid vertex index at line %d (from=%d, to=%d)\n", 
                           line_num, from+1, to+1);
                    graph_free(graph);
                    fclose(fp);
                    return NULL;
                }
                
                // Validate weight (Dijkstra requires non-negative weights)
                if (weight < 0) {
                    fprintf(stderr, "Warning: Negative weight %d at line %d (Dijkstra requires non-negative)\n",
                           weight, line_num);
                }
                
                // Add edge
                graph_add_edge(graph, from, to, weight);
                edges_read++;
                break;
            }
            
            default: {
                // Unknown line type - warn but continue
                fprintf(stderr, "Warning: Unknown line type '%c' at line %d\n", 
                       line[0], line_num);
                break;
            }
        }
    }
    
    fclose(fp);
    
    // Validation
    if (graph == NULL) {
        fprintf(stderr, "Error: No problem line found in file\n");
        return NULL;
    }
    
    if (edges_read != expected_edges) {
        fprintf(stderr, "Warning: Expected %d edges but read %d edges\n", 
               expected_edges, edges_read);
    }
    
    printf("Successfully loaded graph: %d vertices, %d edges\n", 
           graph->num_vertices, graph->num_edges);
    
    return graph;
}

/**
 * Free result structure
 * 
 * @param res Result to free
 */
void dijkstra_result_free(dijkstra_result_t* res){
    if (res == NULL) return;
    
    free(res->distances);
    free(res->predecessors);
    free(res);
}

/**
 * Get path from source to target
 * 
 * @param res Result structure from dijkstra
 * @param target Target vertex
 * @param path_length Output: length of path
 * @return Array of vertices in path (NULL if unreachable, caller must free)
 */
int* dijkstra_get_path(const dijkstra_result_t* res, int target, int* path_length){
    // Check if target is reachable
    if (res->distances[target] == INT_MAX) {
        *path_length = 0;
        return NULL;
    }
    
    // Count path length by backtracking
    int len = 0;
    int v = target;
    while (v != -1) {
        len++;
        v = res->predecessors[v];
    }
    
    // Allocate path array
    int* path = malloc(len * sizeof(int));
    *path_length = len;
    
    // Fill path by backtracking (reverse order)
    v = target;
    for (int i = len - 1; i >= 0; i--) {
        path[i] = v;
        v = res->predecessors[v];
    }
    
    return path;
}

/**
 * Get shortest distance to target
 */
int dijkstra_get_distance(const dijkstra_result_t* result, int target){
    if (target < 0 || target >= result->num_vertices) {
        return INF;
    }
    return result->distances[target];
}

/**
 * Check if vertex is reachable
 */
bool dijkstra_is_reachable(const dijkstra_result_t* result, int target){
    return dijkstra_get_distance(result, target) != INF;
}

/**
 * Print dijkstra result
 */
void dijkstra_print_result(const dijkstra_result_t* result){
    printf("\n=== Dijkstra Result ===\n");
    printf("Heap type: %s\n", heap_type_name(result->heap_type));
    printf("Source: %d\n", result->source);
    printf("Vertices: %d\n", result->num_vertices);
    printf("Operations: %lld\n", result->num_operations);
    printf("Time: %.3f ms\n", result->time_ms);
    printf("\nDistances from source %d:\n", result->source);
    
    for (int v = 0; v < result->num_vertices && v < 10; v++) {
        if (result->distances[v] == INF) {
            printf("  %d: INF (unreachable)\n", v);
        } else {
            printf("  %d: %d\n", v, result->distances[v]);
        }
    }
    if (result->num_vertices > 10) {
        printf("  ... (%d more vertices)\n", result->num_vertices - 10);
    }
}

/**
 * Get heap type name
 */
const char* heap_type_name(heap_type_t type){
    switch(type) {
        case HEAP_TYPE_FIBONACCI:
            return "Fibonacci Heap";
        case HEAP_TYPE_BINARY:
            return "Binary Heap";
        case HEAP_TYPE_PAIRING:
            return "Pairing Heap";
        default:
            return "Unknown Heap";
    }
}