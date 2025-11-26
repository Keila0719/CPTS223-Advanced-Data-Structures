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
        if (!a) return b;
        if (!b) return a;

        // Max heap: root with larger value stays on top
        if (b->data < a->data) std::swap(a, b);

        // b becomes first child of a
        b->sibling = a->child;
        a->child = b;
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

    // Insert a new element
    void insert(const T& value) {
        std::shared_ptr<Node> newNode = std::make_shared<Node>(value);
        root = mergeHeaps(root, newNode);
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
        root = mergeHeaps(root, other.root);
        heapSize += other.heapSize;
        other.root = nullptr;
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
