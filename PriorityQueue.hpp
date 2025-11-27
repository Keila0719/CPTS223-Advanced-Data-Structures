#ifndef PRIORITYQUEUE_HPP
#define PRIORITYQUEUE_HPP

#include <memory>
#include <iostream>
#include <vector>
#include <algorithm>
#include "Patient.hpp"

template <typename T>
class PriorityQueue {
private:
    struct Node {
        T data;
        std::shared_ptr<Node> child;
        std::shared_ptr<Node> sibling;
        Node(const T& value) : data(value), child(nullptr), sibling(nullptr) {}
    };

    std::shared_ptr<Node> root;
    int heapSize;

    // Merge two pairing heaps
    std::shared_ptr<Node> mergeHeaps(std::shared_ptr<Node> a, std::shared_ptr<Node> b) {
        // Check if either heaps are empty, if it is, return the other heap root
        if (!a) return b;
        if (!b) return a;

        // Max heap: root with larger value stays on top
        // Currently the b root is on top. CHeck if a is greater and if it is, swap them
        if (b->data < a->data) std::swap(a, b);

        // make the smaller heap, b, as the child of a
        b->sibling = a->child;
        a->child = b;

        // After merging them, return the root of the merged heap
        return a;
    }

    // Merge list of siblings (used after pop)
    std::shared_ptr<Node> mergeSiblings(std::shared_ptr<Node> first) {
        if (!first || !first->sibling) return first;

        std::vector<std::shared_ptr<Node>> treeArray;
        while (first) {
            std::shared_ptr<Node> a = first;
            std::shared_ptr<Node> b = first->sibling;
            first = (b ? b->sibling : nullptr);

            a->sibling = nullptr;
            if (b) b->sibling = nullptr;

            treeArray.push_back(mergeHeaps(a, b));
        }

        // Merge from right to left
        std::shared_ptr<Node> result = treeArray.back();
        for (int i = treeArray.size() - 2; i >= 0; --i) {
            result = mergeHeaps(treeArray[i], result);
        }

        return result;
    }

public:
    PriorityQueue() : root(nullptr), heapSize(0) {}

    //
    // Insert a new element
    void insert(const T& value) {
        // Create new node with the value information
        std::shared_ptr<Node> newNode = std::make_shared<Node>(value);
        // Merge the new node with the current heap
        root = mergeHeaps(root, newNode);
        // After merge increase the heap size since new node is added
        heapSize++;
    }

    // Extract max element
    T pop() {
        if (!root) throw std::runtime_error("PriorityQueue is empty.");
        T maxVal = root->data;
        root = mergeSiblings(root->child);
        heapSize--;
        return maxVal;
    }

    // Peek max element
    const T& peek() const {
        if (!root) throw std::runtime_error("PriorityQueue is empty.");
        return root->data;
    }

    // Merge another priority queue
    void merge(PriorityQueue<T>& other) {
        // get the root of the combined heaps
        root = mergeHeaps(root, other.root);
        // increase heap size
        heapSize += other.heapSize;
        // since the heaps are merged, make the other root nullptr, meaning it's empty
        other.root = nullptr;
        // Since it's empty, make the size to 0
        other.heapSize = 0;
    }

    // Clear the heap
    void clear() {
        root = nullptr;
        heapSize = 0;
    }

    int size() const { return heapSize; }
    bool empty() const { return heapSize == 0; }
};

#endif
