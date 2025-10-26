#ifndef PAIRING_HEAP_H
#define PAIRING_HEAP_H

#include <vector>
#include <unordered_map>
#include <utility>
#include <limits>

/**
 * @brief Pairing Heap Node
 */
template<typename T>
struct PairingNode {
    int key;
    T value;
    PairingNode* child;     // Leftmost child
    PairingNode* sibling;   // Right sibling
    PairingNode* parent;
    
    PairingNode(int k, T v) : key(k), value(v), child(nullptr), 
                              sibling(nullptr), parent(nullptr) {}
};

/**
 * @brief Pairing Heap for min-priority queue operations
 * 
 * Simple heap with excellent practical performance.
 * 
 * Time Complexities:
 * - insert: O(1)
 * - find_min: O(1)
 * - extract_min: O(log n) amortized
 * - decrease_key: O(log n) amortized
 */
template<typename T>
class PairingHeap {
public:
    using Element = std::pair<int, T>;  // (key, value)
    
    /**
     * @brief Construct a new Pairing Heap object
     */
    PairingHeap();
    
    /**
     * @brief Destroy the Pairing Heap object
     */
    ~PairingHeap();
    
    /**
     * @brief Insert a new element
     * @param key Priority key
     * @param value Associated value
     * @return Pointer to the newly created node
     */
    PairingNode<T>* insert(int key, T value);
    
    /**
     * @brief Check if heap is empty
     * @return true if empty, false otherwise
     */
    bool isEmpty() const { return numNodes == 0; }
    
    /**
     * @brief Get the minimum element
     * @return Pair of (key, value), or {INF, T()} if empty
     */
    Element getMin() const;
    
    /**
     * @brief Extract and remove the minimum element
     * @return Pair of (key, value), or {INF, T()} if empty
     */
    Element extractMin();
    
    /**
     * @brief Decrease the key of a node
     * @param node Node to update
     * @param newKey New key value (must be less than current key)
     */
    void decreaseKey(PairingNode<T>* node, int newKey);
    
    /**
     * @brief Get number of nodes in the heap
     * @return Number of nodes
     */
    int size() const { return numNodes; }

private:
    PairingNode<T>* root;
    int numNodes;
    
    static constexpr int INF = std::numeric_limits<int>::max();
    
    // Helper methods
    PairingNode<T>* merge(PairingNode<T>* h1, PairingNode<T>* h2);
    PairingNode<T>* mergePairs(PairingNode<T>* firstChild);
    void cut(PairingNode<T>* node);
    void destroyTree(PairingNode<T>* node);
};

// Template implementation
template<typename T>
PairingHeap<T>::PairingHeap() : root(nullptr), numNodes(0) {}

template<typename T>
PairingHeap<T>::~PairingHeap() {
    destroyTree(root);
}

template<typename T>
void PairingHeap<T>::destroyTree(PairingNode<T>* node) {
    if (!node) return;
    
    destroyTree(node->child);
    destroyTree(node->sibling);
    delete node;
}

template<typename T>
PairingNode<T>* PairingHeap<T>::insert(int key, T value) {
    PairingNode<T>* node = new PairingNode<T>(key, value);
    root = merge(root, node);
    numNodes++;
    return node;
}

template<typename T>
typename PairingHeap<T>::Element PairingHeap<T>::getMin() const {
    if (!root) {
        return {INF, T()};
    }
    return {root->key, root->value};
}

template<typename T>
typename PairingHeap<T>::Element PairingHeap<T>::extractMin() {
    if (!root) {
        return {INF, T()};
    }
    
    Element minElem = {root->key, root->value};
    PairingNode<T>* oldRoot = root;
    
    if (root->child) {
        root = mergePairs(root->child);
        if (root) {
            root->parent = nullptr;
        }
    } else {
        root = nullptr;
    }
    
    delete oldRoot;
    numNodes--;
    return minElem;
}

template<typename T>
void PairingHeap<T>::decreaseKey(PairingNode<T>* node, int newKey) {
    if (newKey > node->key) {
        return;
    }
    
    node->key = newKey;
    
    if (node->parent) {
        cut(node);
        root = merge(root, node);
    }
}

template<typename T>
PairingNode<T>* PairingHeap<T>::merge(PairingNode<T>* h1, PairingNode<T>* h2) {
    if (!h1) return h2;
    if (!h2) return h1;
    
    if (h1->key <= h2->key) {
        h2->sibling = h1->child;
        if (h1->child) {
            h1->child->parent = nullptr;
        }
        h1->child = h2;
        h2->parent = h1;
        return h1;
    } else {
        h1->sibling = h2->child;
        if (h2->child) {
            h2->child->parent = nullptr;
        }
        h2->child = h1;
        h1->parent = h2;
        return h2;
    }
}

template<typename T>
PairingNode<T>* PairingHeap<T>::mergePairs(PairingNode<T>* firstChild) {
    if (!firstChild) {
        return nullptr;
    }
    
    if (!firstChild->sibling) {
        firstChild->parent = nullptr;
        return firstChild;
    }
    
    // Collect all siblings
    std::vector<PairingNode<T>*> siblings;
    PairingNode<T>* current = firstChild;
    while (current) {
        PairingNode<T>* next = current->sibling;
        current->sibling = nullptr;
        current->parent = nullptr;
        siblings.push_back(current);
        current = next;
    }
    
    // First pass: merge pairs left to right
    std::vector<PairingNode<T>*> merged;
    for (size_t i = 0; i < siblings.size(); i += 2) {
        if (i + 1 < siblings.size()) {
            merged.push_back(merge(siblings[i], siblings[i + 1]));
        } else {
            merged.push_back(siblings[i]);
        }
    }
    
    // Second pass: merge from right to left
    PairingNode<T>* result = merged.back();
    for (int i = merged.size() - 2; i >= 0; i--) {
        result = merge(merged[i], result);
    }
    
    return result;
}

template<typename T>
void PairingHeap<T>::cut(PairingNode<T>* node) {
    if (!node->parent) return;
    
    PairingNode<T>* parent = node->parent;
    
    if (parent->child == node) {
        parent->child = node->sibling;
    } else {
        PairingNode<T>* prev = parent->child;
        while (prev->sibling != node) {
            prev = prev->sibling;
        }
        prev->sibling = node->sibling;
    }
    
    node->parent = nullptr;
    node->sibling = nullptr;
}

#endif // PAIRING_HEAP_H
