#pragma once
#include "Player.hpp"
#include "Questions.hpp"

template <typename T>
class Node {
public:
	T data;
	Node<T>* next;
	Node(const T& d, Node* nextNode = nullptr) :data(d), next(nextNode) {}

};
