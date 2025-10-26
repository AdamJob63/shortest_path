#ifndef BINARY_HEAP_H
#define BINARY_HEAP_H

#include <vector>
#include <unordered_map>
#include <utility>
#include <limits>

/**
 * @brief Binary Min-Heap for priority queue operations
 * 
 * Time Complexities:
 * - insert: O(log n)
 * - find_min: O(1)
 * - extract_min: O(log n)
 * - decrease_key: O(log n)
 */
template<typename T>
class BinaryHeap {
public:
    using Element = std::pair<int, T>;  // (key, value)
    
    /**
     * @brief Construct a new Binary Heap object
     */
    BinaryHeap();
    
    /**
     * @brief Insert a new element
     * @param key Priority key
     * @param value Associated value
     */
    void insert(int key, T value);
    
    /**
     * @brief Check if heap is empty
     * @return true if empty, false otherwise
     */
    bool isEmpty() const { return heap.empty(); }
    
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
     * @brief Decrease the key of an element
     * @param value Value to find and update
     * @param newKey New key value (must be less than current key)
     * @return true if successful, false otherwise
     */
    bool decreaseKey(T value, int newKey);
    
    /**
     * @brief Get number of elements in the heap
     * @return Number of elements
     */
    int size() const { return heap.size(); }

private:
    std::vector<Element> heap;
    std::unordered_map<T, int> position;  // Map value to index in heap
    
    static constexpr int INF = std::numeric_limits<int>::max();
    
    // Helper methods
    void bubbleUp(int index);
    void bubbleDown(int index);
    void swap(int i, int j);
    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return 2 * i + 1; }
    int rightChild(int i) const { return 2 * i + 2; }
};

// Template implementation
template<typename T>
BinaryHeap<T>::BinaryHeap() {}

template<typename T>
void BinaryHeap<T>::insert(int key, T value) {
    heap.push_back({key, value});
    int index = heap.size() - 1;
    position[value] = index;
    bubbleUp(index);
}

template<typename T>
typename BinaryHeap<T>::Element BinaryHeap<T>::getMin() const {
    if (heap.empty()) {
        return {INF, T()};
    }
    return heap[0];
}

template<typename T>
typename BinaryHeap<T>::Element BinaryHeap<T>::extractMin() {
    if (heap.empty()) {
        return {INF, T()};
    }
    
    Element minElem = heap[0];
    position.erase(minElem.second);
    
    if (heap.size() > 1) {
        Element lastElem = heap.back();
        heap.pop_back();
        heap[0] = lastElem;
        position[lastElem.second] = 0;
        bubbleDown(0);
    } else {
        heap.pop_back();
    }
    
    return minElem;
}

template<typename T>
bool BinaryHeap<T>::decreaseKey(T value, int newKey) {
    auto it = position.find(value);
    if (it == position.end()) {
        return false;
    }
    
    int index = it->second;
    if (newKey > heap[index].first) {
        return false;
    }
    
    heap[index].first = newKey;
    bubbleUp(index);
    return true;
}

template<typename T>
void BinaryHeap<T>::bubbleUp(int index) {
    while (index > 0) {
        int parentIdx = parent(index);
        if (heap[index].first >= heap[parentIdx].first) {
            break;
        }
        swap(index, parentIdx);
        index = parentIdx;
    }
}

template<typename T>
void BinaryHeap<T>::bubbleDown(int index) {
    int size = heap.size();
    
    while (true) {
        int left = leftChild(index);
        int right = rightChild(index);
        int smallest = index;
        
        if (left < size && heap[left].first < heap[smallest].first) {
            smallest = left;
        }
        
        if (right < size && heap[right].first < heap[smallest].first) {
            smallest = right;
        }
        
        if (smallest == index) {
            break;
        }
        
        swap(index, smallest);
        index = smallest;
    }
}

template<typename T>
void BinaryHeap<T>::swap(int i, int j) {
    position[heap[i].second] = j;
    position[heap[j].second] = i;
    std::swap(heap[i], heap[j]);
}

#endif // BINARY_HEAP_H
