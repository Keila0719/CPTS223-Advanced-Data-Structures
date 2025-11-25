#ifndef PRIORITY_QUEUE_HPP
#define PRIORITY_QUEUE_HPP

#include "pairing_heap.hpp"   // your mergeable heap
#include <stdexcept>

template <typename T, typename Compare>
class PriorityQueue {
private:
    PairingHeap<T, Compare> heap;

public:
    PriorityQueue() = default;

    // Insert a new element into the queue
    void push(const T& value) {
        heap.insert(value);
    }

    // Return highest priority element (max)
    const T& peek() const {
        if (heap.isEmpty())
            throw std::runtime_error("PriorityQueue is empty.");
        return heap.getMax();
    }

    // Remove and return highest priority element
    T pop() {
        if (heap.isEmpty())
            throw std::runtime_error("PriorityQueue is empty.");
        return heap.extractMax();
    }

    // Merge with another priority queue (used in hospital close)
    void merge(PriorityQueue<T, Compare>& other) {
        heap.merge(other.heap);
    }

    // Check empty
    bool empty() const {
        return heap.isEmpty();
    }

    // Number of elements (optional)
    int size() const {
        return heap.size();
    }
};

#endif