#ifndef FIBONACCI_HEAP_H
#define FIBONACCI_HEAP_H

#include <vector>
#include <unordered_map>
#include <cmath>
#include <limits>

/**
 * @brief Fibonacci Heap Node
 */
template<typename T>
struct FibNode {
    int key;              // Priority key (distance)
    T value;              // Associated value (vertex)
    int degree;           // Number of children
    bool mark;            // Whether node has lost a child
    FibNode* parent;
    FibNode* child;
    FibNode* left;
    FibNode* right;
    
    FibNode(int k, T v) : key(k), value(v), degree(0), mark(false),
                          parent(nullptr), child(nullptr), left(this), right(this) {}
};

/**
 * @brief Fibonacci Heap for min-priority queue operations
 * 
 * Time Complexities:
 * - insert: O(1) amortized
 * - find_min: O(1)
 * - extract_min: O(log n) amortized
 * - decrease_key: O(1) amortized
 */
template<typename T>
class FibonacciHeap {
public:
    /**
     * @brief Construct a new Fibonacci Heap object
     */
    FibonacciHeap();
    
    /**
     * @brief Destroy the Fibonacci Heap object
     */
    ~FibonacciHeap();
    
    /**
     * @brief Insert a new element
     * @param key Priority key
     * @param value Associated value
     * @return Pointer to the newly created node
     */
    FibNode<T>* insert(int key, T value);
    
    /**
     * @brief Check if heap is empty
     * @return true if empty, false otherwise
     */
    bool isEmpty() const { return numNodes == 0; }
    
    /**
     * @brief Get the minimum element
     * @return Pointer to minimum node, or nullptr if empty
     */
    FibNode<T>* getMin() const { return minNode; }
    
    /**
     * @brief Extract and remove the minimum element
     * @return Pointer to the extracted node (caller should delete)
     */
    FibNode<T>* extractMin();
    
    /**
     * @brief Decrease the key of a node
     * @param node Node to update
     * @param newKey New key value (must be less than current key)
     */
    void decreaseKey(FibNode<T>* node, int newKey);
    
    /**
     * @brief Get number of nodes in the heap
     * @return Number of nodes
     */
    int size() const { return numNodes; }

private:
    FibNode<T>* minNode;
    int numNodes;
    
    // Helper methods
    void addToRootList(FibNode<T>* node);
    void removeFromRootList(FibNode<T>* node);
    void consolidate();
    void link(FibNode<T>* child, FibNode<T>* parent);
    void cut(FibNode<T>* child, FibNode<T>* parent);
    void cascadingCut(FibNode<T>* node);
    void destroyTree(FibNode<T>* node);
};

// Template implementation
template<typename T>
FibonacciHeap<T>::FibonacciHeap() : minNode(nullptr), numNodes(0) {}

template<typename T>
FibonacciHeap<T>::~FibonacciHeap() {
    if (minNode) {
        // Destroy all trees in root list
        FibNode<T>* current = minNode;
        do {
            FibNode<T>* next = current->right;
            destroyTree(current);
            current = next;
        } while (current != minNode);
    }
}

template<typename T>
void FibonacciHeap<T>::destroyTree(FibNode<T>* node) {
    if (!node) return;
    
    // Destroy all children first
    if (node->child) {
        FibNode<T>* child = node->child;
        do {
            FibNode<T>* next = child->right;
            destroyTree(child);
            child = next;
        } while (child != node->child);
    }
    
    delete node;
}

template<typename T>
FibNode<T>* FibonacciHeap<T>::insert(int key, T value) {
    FibNode<T>* node = new FibNode<T>(key, value);
    
    if (!minNode) {
        minNode = node;
    } else {
        addToRootList(node);
        if (node->key < minNode->key) {
            minNode = node;
        }
    }
    
    numNodes++;
    return node;
}

template<typename T>
void FibonacciHeap<T>::addToRootList(FibNode<T>* node) {
    node->left = minNode;
    node->right = minNode->right;
    minNode->right->left = node;
    minNode->right = node;
}

template<typename T>
void FibonacciHeap<T>::removeFromRootList(FibNode<T>* node) {
    node->left->right = node->right;
    node->right->left = node->left;
}

template<typename T>
FibNode<T>* FibonacciHeap<T>::extractMin() {
    FibNode<T>* z = minNode;
    
    if (z) {
        // Add all children to root list
        if (z->child) {
            FibNode<T>* child = z->child;
            do {
                FibNode<T>* next = child->right;
                addToRootList(child);
                child->parent = nullptr;
                child = next;
            } while (child != z->child);
        }
        
        // Remove z from root list
        removeFromRootList(z);
        
        if (z == z->right) {
            minNode = nullptr;
        } else {
            minNode = z->right;
            consolidate();
        }
        
        numNodes--;
    }
    
    return z;
}

template<typename T>
void FibonacciHeap<T>::consolidate() {
    int maxDegree = static_cast<int>(std::log2(numNodes)) + 1;
    std::vector<FibNode<T>*> degreeTable(maxDegree * 2, nullptr);
    
    // Collect all roots
    std::vector<FibNode<T>*> roots;
    FibNode<T>* current = minNode;
    do {
        roots.push_back(current);
        current = current->right;
    } while (current != minNode);
    
    // Consolidate
    for (FibNode<T>* w : roots) {
        FibNode<T>* x = w;
        int d = x->degree;
        
        while (degreeTable[d]) {
            FibNode<T>* y = degreeTable[d];
            if (x->key > y->key) {
                std::swap(x, y);
            }
            link(y, x);
            degreeTable[d] = nullptr;
            d++;
        }
        degreeTable[d] = x;
    }
    
    // Rebuild root list
    minNode = nullptr;
    for (FibNode<T>* node : degreeTable) {
        if (node) {
            if (!minNode) {
                minNode = node;
                node->left = node;
                node->right = node;
            } else {
                addToRootList(node);
                if (node->key < minNode->key) {
                    minNode = node;
                }
            }
        }
    }
}

template<typename T>
void FibonacciHeap<T>::link(FibNode<T>* child, FibNode<T>* parent) {
    // Remove child from root list
    removeFromRootList(child);
    
    // Make child a child of parent
    if (!parent->child) {
        parent->child = child;
        child->left = child;
        child->right = child;
    } else {
        child->left = parent->child;
        child->right = parent->child->right;
        parent->child->right->left = child;
        parent->child->right = child;
    }
    
    child->parent = parent;
    parent->degree++;
    child->mark = false;
}

template<typename T>
void FibonacciHeap<T>::decreaseKey(FibNode<T>* x, int newKey) {
    if (newKey > x->key) {
        return; // Invalid operation
    }
    
    x->key = newKey;
    FibNode<T>* y = x->parent;
    
    if (y && x->key < y->key) {
        cut(x, y);
        cascadingCut(y);
    }
    
    if (x->key < minNode->key) {
        minNode = x;
    }
}

template<typename T>
void FibonacciHeap<T>::cut(FibNode<T>* child, FibNode<T>* parent) {
    // Remove child from parent's child list
    if (child->right == child) {
        parent->child = nullptr;
    } else {
        if (parent->child == child) {
            parent->child = child->right;
        }
        child->left->right = child->right;
        child->right->left = child->left;
    }
    
    parent->degree--;
    
    // Add child to root list
    addToRootList(child);
    child->parent = nullptr;
    child->mark = false;
}

template<typename T>
void FibonacciHeap<T>::cascadingCut(FibNode<T>* y) {
    FibNode<T>* z = y->parent;
    if (z) {
        if (!y->mark) {
            y->mark = true;
        } else {
            cut(y, z);
            cascadingCut(z);
        }
    }
}

#endif // FIBONACCI_HEAP_H
