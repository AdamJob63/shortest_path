/**
 * Test program for DIMACS file loader
 * 
 * Usage: test_dimacs_loader <graph_file.gr>
 */

#include "../include/dijkstra.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <graph_file.gr>\n", argv[0]);
        printf("\nExample:\n");
        printf("  %s data/ch9-1.1/docs/format/samples/sample.gr.txt\n", argv[0]);
        return 1;
    }
    
    const char* filename = argv[1];
    
    printf("=== DIMACS Graph Loader Test ===\n\n");
    printf("Loading file: %s\n\n", filename);
    
    // Load graph
    graph_t* graph = graph_load_dimacs(filename);
    
    if (graph == NULL) {
        printf("\n❌ Failed to load graph\n");
        return 1;
    }
    
    printf("\n✅ Graph loaded successfully!\n\n");
    
    // Print statistics
    graph_print_stats(graph);
    
    // Print first few edges for verification
    printf("\nFirst few edges:\n");
    int count = 0;
    for (int v = 0; v < graph->num_vertices && count < 10; v++) {
        for (graph_edge_t* e = graph->edges[v]; e != NULL && count < 10; e = e->next) {
            printf("  %d -> %d (weight: %d)\n", v, e->to, e->weight);
            count++;
        }
    }
    if (graph->num_edges > 10) {
        printf("  ... (%d more edges)\n", graph->num_edges - 10);
    }
    
    // Test Dijkstra on this graph
    if (graph->num_vertices > 0) {
        printf("\n=== Testing Dijkstra Algorithm ===\n");
        printf("Running from source vertex 0...\n\n");
        
        dijkstra_result_t* result = dijkstra_run(graph, 0, HEAP_TYPE_FIBONACCI);
        
        if (result != NULL) {
            printf("✅ Dijkstra completed successfully\n");
            printf("Operations performed: %lld\n\n", result->num_operations);
            
            // Show distances to first few vertices
            printf("Distances from vertex 0:\n");
            for (int v = 0; v < graph->num_vertices && v < 10; v++) {
                if (result->distances[v] == INF) {
                    printf("  to %d: INF (unreachable)\n", v);
                } else {
                    printf("  to %d: %d\n", v, result->distances[v]);
                    
                    // Show path
                    int path_len;
                    int* path = dijkstra_get_path(result, v, &path_len);
                    if (path != NULL && path_len > 1) {
                        printf("    path: ");
                        for (int i = 0; i < path_len; i++) {
                            printf("%d", path[i]);
                            if (i < path_len - 1) printf(" -> ");
                        }
                        printf("\n");
                        free(path);
                    }
                }
            }
            
            dijkstra_result_free(result);
        } else {
            printf("❌ Dijkstra failed\n");
        }
    }
    
    // Cleanup
    graph_free(graph);
    
    printf("\n=== Test Complete ===\n");
    
    return 0;
}
