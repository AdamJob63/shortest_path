#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Fibonacci Heap Implementation
 * 
 * A Fibonacci heap is a data structure for priority queue operations,
 * consisting of a collection of heap-ordered trees. It supports:
 * - Insert: O(1)
 * - Find minimum: O(1)
 * - Extract minimum: O(log n) amortized
 * - Decrease key: O(1) amortized
 * - Delete: O(log n) amortized
 * - Merge: O(1)
 * 
 * This implementation is designed for use with Dijkstra's algorithm.
 */

/**
 * Fibonacci Heap Node Structure
 * Forms a doubly-linked circular list at each level
 */
typedef struct fib_node fib_node;
typedef struct fib_node{
    int vertex;                    // Vertex ID in graph (for Dijkstra)
    int key;                       // Key value (distance in Dijkstra)
    int degree;                    // Number of children
    struct fib_node* left;         // Left sibling in circular list
    struct fib_node* right;        // Right sibling in circular list
    struct fib_node* child;        // Pointer to one child (children form circular list)
    struct fib_node* parent;       // Parent node (NULL if in root list)
    bool mark;                     // Whether node has lost a child since becoming a child
};

/* Forward declarations of internal functions */
fib_node* fib_find_min(fib_node* root);
fib_node* fib_make_child(fib_node* a, fib_node* b);
fib_node* fib_cut(fib_node* root, fib_node* node);
fib_node* fib_cascading_cut(fib_node* root, fib_node* node);

/**
 * Combine two circular doubly-linked lists
 * Merges list b into list a and returns the merged list
 * Time Complexity: O(1)
 * 
 * @param a First circular list (can be NULL)
 * @param b Second circular list (can be NULL)
 * @return Pointer to the merged circular list
 */
fib_node* fib_combine (fib_node* a, fib_node* b) {

    // Handle NULL cases
    if (a == NULL) return b;
    if (b == NULL) return a;

    // Connect the two circular lists
    // Save a's left neighbor
    fib_node* temp = a->left;
    
    // Connect a to b's left neighbor
    a->left = b->left;
    b->left->right = a;
    
    // Connect b to temp (a's original left neighbor)
    b->left = temp;
    temp->right = b;

    return a;
}

/**
 * Extract (delete) the minimum node from the Fibonacci heap
 * This is the core operation that performs consolidation
 * Time Complexity: O(log n) amortized
 * 
 * @param root Pointer to a node in the root list
 * @return Pointer to the new root list (or NULL if heap becomes empty)
 */
fib_node* fib_delete_min (fib_node* root) {

    // Find the minimum node
    fib_node* min = fib_find_min(root);
    if (min == NULL) return NULL;

    // Step 1: Add all children of min to the root list
    if(min->child != NULL){
        fib_node* child = min->child;
        fib_node* start = child;
        
        // Use do-while to traverse the circular child list
        do {
            fib_node* next_child = child->right;
            child->parent = NULL;  // Clear parent pointer
            root = fib_combine(root, child);
            child = next_child;
        } while(child != start);
    }

    // Step 2: Remove min from root list
    if (min->right == min) {
        // min is the only node in the heap
        free(min);
        return NULL;
    }
    
    min->left->right = min->right;
    min->right->left = min->left;
    root = min->right;  // Update root pointer
    
    // Step 3: Consolidate - merge trees of same degree
    // Calculate max possible degree: log_phi(n) ≈ log2(n)
    int max_degree = 0;
    fib_node* temp = root;
    do {
        if (temp->degree > max_degree) 
            max_degree = temp->degree;
        temp = temp->right;
    } while(temp != root);
    max_degree += 2;  // Add buffer for safety
    
    // Create degree table (array of tree roots indexed by degree)
    fib_node** degree_table = (fib_node**)calloc(max_degree + 1, sizeof(fib_node*));
    
    // Collect all root nodes into an array (list will change during consolidation)
    int root_count = 0;
    temp = root;
    do {
        root_count++;
        temp = temp->right;
    } while(temp != root);
    
    fib_node** roots = (fib_node**)malloc(root_count * sizeof(fib_node*));
    temp = root;
    for(int i = 0; i < root_count; i++) {
        roots[i] = temp;
        temp = temp->right;
    }
    
    // Process each root node
    for(int i = 0; i < root_count; i++) {
        fib_node* node = roots[i];
        int d = node->degree;
        
        // Merge with existing trees of same degree
        while(degree_table[d] != NULL) {
            fib_node* other = degree_table[d];
            node = fib_make_child(node, other);
            degree_table[d] = NULL;
            d = node->degree;  // Use updated degree
        }
        degree_table[d] = node;
    }
    
    // Step 4: Reconstruct root list from degree table
    root = NULL;
    for(int i = 0; i <= max_degree; i++) {
        if(degree_table[i] != NULL) {
            if(root == NULL) {
                root = degree_table[i];
                root->left = root->right = root;
            } else {
                root = fib_combine(root, degree_table[i]);
            }
        }
    }
    
    // Clean up
    free(degree_table);
    free(roots);
    free(min);  // Free the deleted minimum node
    
    return root;  // Return the new root, not the deleted node
}

/**
 * Find the node with minimum key in the root list
 * Time Complexity: O(r) where r is the number of trees in root list
 * In practice, after consolidation, r = O(log n)
 * 
 * @param root Pointer to a node in the root list
 * @return Pointer to the minimum node (or NULL if empty)
 */
fib_node* fib_find_min(fib_node* root){
    if(root == NULL) return NULL;
    
    fib_node* min = root;
    fib_node* temp = root->right;  // Fixed: was root->next
    
    // Traverse the circular root list
    while(temp != root){
        if(temp->key < min->key) 
            min = temp;
        temp = temp->right;
    }
    
    return min;
}

/**
 * Make one node a child of another (link operation)
 * Used during consolidation to merge two trees of the same degree
 * Always makes the node with larger key the child of the smaller one
 * Time Complexity: O(1)
 * 
 * @param a First node
 * @param b Second node
 * @return The node with smaller key (becomes parent)
 */
fib_node* fib_make_child(fib_node* a, fib_node* b){
    // Ensure a has smaller key (a becomes parent)
    if(a->key > b->key){
        fib_node* temp = a;
        a = b;
        b = temp;
    }

    // Remove b from root list (if needed) and add to a's children
    a->child = fib_combine(a->child, b);
    b->parent = a;
    a->degree++;
    b->mark = false;  // Reset mark when becoming a child

    return a;
}

/**
 * Decrease the key of a node
 * If the new key violates heap property, cut the node and perform cascading cut
 * Time Complexity: O(1) amortized
 * 
 * @param root Pointer to a node in the root list
 * @param node The node whose key to decrease
 * @param new_key The new key value (must be <= current key)
 * @return Pointer to the root list (may change due to cuts)
 */
fib_node* fib_decrease_key (fib_node* root, fib_node* node, int new_key){
    // Update the key
    node->key = new_key;

    // If node is in root list or doesn't violate heap property, we're done
    if(node->parent == NULL) 
        return root;

    if (node->key >= node->parent->key) 
        return root;

    // Heap property violated - cut node and perform cascading cut on parent
    fib_node* parent = node->parent;
    root = fib_cut(root, node);
    root = fib_cascading_cut(root, parent);
    
    return root;
}

/**
 * Cascading cut operation
 * When a node loses a child, mark it. If already marked, cut it recursively.
 * This maintains the bound on maximum degree.
 * Time Complexity: O(1) amortized (though may cut multiple nodes)
 * 
 * @param root Pointer to a node in the root list
 * @param node The node that just lost a child
 * @return Pointer to the root list (may change due to cuts)
 */
fib_node* fib_cascading_cut (fib_node* root, fib_node* node){
    // If node is in root list, no need to do anything
    if(node->parent == NULL) return root;

    // First time losing a child: just mark it
    if (node->mark == false){
        node->mark = true;
        return root;
    }

    // Second time losing a child: cut it and recursively check parent
    fib_node* parent = node->parent;  // Save parent before cut
    root = fib_cut(root, node);
    root = fib_cascading_cut(root, parent);
    
    return root;
}

/**
 * Cut a node from its parent and add it to the root list
 * Time Complexity: O(1)
 * 
 * @param root Pointer to a node in the root list
 * @param node The node to cut from its parent
 * @return Pointer to the root list
 */
fib_node* fib_cut(fib_node* root, fib_node* node){
    // If already in root list, nothing to do
    if(node->parent == NULL) return root;

    // Remove node from parent's child list
    fib_node* parent = node->parent;
    parent->degree--;
    
    // Update parent's child pointer if necessary
    if (parent->child == node) {
        if (node == node->right) {
            // node is the only child
            parent->child = NULL;
        } else {
            // node has siblings, update parent's child pointer
            parent->child = node->right;
        }
    }
    
    // Remove node from sibling list
    node->left->right = node->right;
    node->right->left = node->left;

    // Add node to root list
    node->left = node->right = node;  // Make node a single-node circular list
    node->parent = NULL;
    node->mark = false;  // Reset mark when moving to root list
    root = fib_combine(root, node);

    return root;
}

/**
 * Create a new Fibonacci heap node
 * Time Complexity: O(1)
 * 
 * @param key The key value (distance in Dijkstra's algorithm)
 * @param vertex The vertex ID in the graph
 * @return Pointer to the newly created node
 */
fib_node* fib_create_node(int key, int vertex){
    fib_node* new_node = (fib_node*)malloc(sizeof(fib_node));
    new_node->key = key;
    new_node->vertex = vertex;
    new_node->degree = 0;
    new_node->mark = false;
    new_node->child = NULL;
    new_node->parent = NULL;
    new_node->left = new_node;
    new_node->right = new_node;
    return new_node;
}

/**
 * Insert a new node into the Fibonacci heap
 * Time Complexity: O(1)
 * 
 * @param root Pointer to a node in the root list (or NULL for empty heap)
 * @param key The key value (distance in Dijkstra's algorithm)
 * @param vertex The vertex ID in the graph
 * @return Pointer to the new root list
 */
fib_node* fib_insert(fib_node* root, int key, int vertex){
    fib_node* new_node = fib_create_node(key, vertex);
    return fib_combine(root, new_node);
}

/**
 * Initialize Fibonacci heap for Dijkstra's algorithm
 * Inserts all vertices with initial distances
 * Time Complexity: O(n)
 * 
 * @param num_vertices Number of vertices in graph
 * @param source Source vertex (gets distance 0)
 * @param node_map Output array to store node pointers for each vertex
 * @return Pointer to the root of the heap
 */
fib_node* fib_init_dijkstra(int num_vertices, int source, fib_node** node_map){
    fib_node* root = NULL;
    
    for(int v = 0; v < num_vertices; v++){
        int dist = (v == source) ? 0 : INT_MAX;
        
        // Create new node
        fib_node* new_node = fib_create_node(dist, v);
        
        // Store node pointer in map (CRITICAL for decrease_key)
        node_map[v] = new_node;
        
        // Combine into heap
        root = fib_combine(root, new_node);
    }
    
    return root;
}

/**
 * Extract minimum node and return its info (optimized version)
 * Combines find_min and delete_min into one operation
 * Time Complexity: O(log n) amortized
 * 
 * @param root Pointer to a node in the root list
 * @param vertex Output: vertex ID of the minimum node
 * @param key Output: key value of the minimum node
 * @return Pointer to the new root list (or NULL if heap becomes empty)
 */
fib_node* fib_extract_min(fib_node* root, int* vertex, int* key){
    // Find minimum node
    fib_node* min = fib_find_min(root);
    
    if (min == NULL) {
        // Heap is empty
        if (vertex) *vertex = -1;
        if (key) *key = INT_MAX;
        return NULL;
    }
    
    // Extract information before deletion
    if (vertex) *vertex = min->vertex;
    if (key) *key = min->key;
    
    // Delete minimum and return new root
    return fib_delete_min(root);
}

/**
 * Check if the Fibonacci heap is empty
 * Time Complexity: O(1)
 * 
 * @param root Pointer to a node in the root list
 * @return true if empty, false otherwise
 */
bool fib_is_empty(fib_node* root){
    return root == NULL;
}

/**
 * Free all nodes in the Fibonacci heap (post-order traversal)
 * Time Complexity: O(n)
 * 
 * @param root Pointer to a node in the root list
 */
void fib_destroy(fib_node* root){
    if(root == NULL) return;
    
    // Mark the starting point
    fib_node* start = root;
    fib_node* current = root;
    
    do {
        fib_node* next = current->right;
        
        // Recursively free children
        if(current->child != NULL){
            fib_destroy(current->child);
        }
        
        free(current);
        current = next;
    } while(current != start);
}
