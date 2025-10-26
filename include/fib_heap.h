#ifndef FIB_HEAP_H
#define FIB_HEAP_H

#include <stdbool.h>

/**
 * Fibonacci Heap API
 * 
 * This header provides the interface for a Fibonacci heap implementation
 * optimized for use in Dijkstra's shortest path algorithm.
 * 
 * Time Complexities:
 * - Insert: O(1)
 * - Find minimum: O(log n) worst case (traverses root list)
 * - Extract minimum: O(log n) amortized
 * - Decrease key: O(1) amortized
 * - Merge: O(1)
 */

/**
 * Fibonacci Heap Node Structure
 * Opaque type - implementation details in fib_heap.c
 */
typedef struct fib_node fib_node;

/* Core Operations */

/**
 * Create a new Fibonacci heap node
 * Time: O(1)
 */
fib_node* fib_create_node(int key, int vertex);

/**
 * Insert a new node into the Fibonacci heap
 * Time: O(1)
 */
fib_node* fib_insert(fib_node* root, int key, int vertex);

/**
 * Find the node with minimum key
 * Time: O(r) where r is number of trees in root list
 */
fib_node* fib_find_min(fib_node* root);

/**
 * Extract (delete) the minimum node
 * Time: O(log n) amortized
 */
fib_node* fib_delete_min(fib_node* root);

/**
 * Extract minimum node and get its info (optimized for Dijkstra)
 * Time: O(log n) amortized
 */
fib_node* fib_extract_min(fib_node* root, int* vertex, int* key);

/**
 * Decrease the key of a node
 * Time: O(1) amortized
 */
fib_node* fib_decrease_key(fib_node* root, fib_node* node, int new_key);

/* Helper Operations */

/**
 * Combine two circular doubly-linked lists
 * Time: O(1)
 */
fib_node* fib_combine(fib_node* a, fib_node* b);

/**
 * Initialize Fibonacci heap for Dijkstra's algorithm
 * Creates heap with all vertices, source at distance 0, others at infinity
 * Time: O(n)
 * 
 * @param num_vertices Number of vertices in graph
 * @param source Source vertex (gets distance 0)
 * @param node_map Output array to store node pointers for each vertex
 * @return Pointer to the root of the heap
 */
fib_node* fib_init_dijkstra(int num_vertices, int source, fib_node** node_map);

/**
 * Check if the Fibonacci heap is empty
 * Time: O(1)
 */
bool fib_is_empty(fib_node* root);

/**
 * Free all nodes in the Fibonacci heap
 * Time: O(n)
 */
void fib_destroy(fib_node* root);

#endif // FIB_HEAP_H
