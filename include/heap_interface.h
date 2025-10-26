#ifndef HEAP_INTERFACE_H
#define HEAP_INTERFACE_H

#include <stdbool.h>

/**
 * Generic Min-Heap Interface for Dijkstra's Algorithm
 * 
 * This interface provides a unified API for different heap implementations
 * (Fibonacci Heap, Binary Heap, Pairing Heap, etc.)
 * 
 * Design Pattern: Strategy Pattern
 * - Allows swapping heap implementations without changing Dijkstra code
 */

/**
 * Opaque heap handle
 * Each implementation will define its own concrete type
 */
typedef void* heap_t;

/**
 * Opaque node handle
 * Used to reference nodes for decrease-key operation
 */
typedef void* heap_node_t;

/**
 * Heap Operations Function Pointers
 * Each heap implementation must provide these operations
 */
typedef struct {
    /**
     * Create an empty heap
     * @return Handle to the new heap
     */
    heap_t (*create)(void);
    
    /**
     * Insert a vertex with given distance
     * @param heap The heap
     * @param vertex Vertex ID
     * @param distance Distance value (key)
     * @return Node handle (for decrease-key)
     */
    heap_node_t (*insert)(heap_t heap, int vertex, int distance);
    
    /**
     * Extract the vertex with minimum distance
     * @param heap The heap
     * @param vertex Output: extracted vertex ID
     * @param distance Output: extracted distance
     * @return true if successful, false if heap is empty
     */
    bool (*extract_min)(heap_t heap, int* vertex, int* distance);
    
    /**
     * Decrease the distance of a vertex
     * @param heap The heap
     * @param node Node handle returned by insert
     * @param new_distance New distance value
     */
    void (*decrease_key)(heap_t heap, heap_node_t node, int new_distance);
    
    /**
     * Check if heap is empty
     * @param heap The heap
     * @return true if empty
     */
    bool (*is_empty)(heap_t heap);
    
    /**
     * Get the number of elements in heap
     * @param heap The heap
     * @return Number of elements
     */
    int (*size)(heap_t heap);
    
    /**
     * Destroy the heap and free all memory
     * @param heap The heap
     */
    void (*destroy)(heap_t heap);
    
    /**
     * Get the name of this heap implementation
     * @return Implementation name (e.g., "Fibonacci Heap")
     */
    const char* (*get_name)(void);
    
} heap_operations_t;

/**
 * Heap type enumeration
 */
typedef enum {
    HEAP_FIBONACCI,
    HEAP_BINARY,
    HEAP_PAIRING,
    // Add more heap types as needed
} heap_type_t;

/**
 * Get heap operations for a specific heap type
 * @param type Heap type
 * @return Pointer to operations structure
 */
const heap_operations_t* get_heap_operations(heap_type_t type);

/**
 * Get heap type name
 * @param type Heap type
 * @return Human-readable name
 */
const char* get_heap_type_name(heap_type_t type);

#endif // HEAP_INTERFACE_H
