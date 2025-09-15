#pragma once
#include "Node.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stack>
#include <functional>
#include <ctime>
#include <algorithm>
#include <filesystem>

using std::cin;
using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::string;
using std::getline;
using std::stringstream;
using std::string;



template <typename T>
class LinkedList {
private:
	Node<T>* head;

public:
	
	LinkedList() : head(nullptr) {}

	~LinkedList() {
		clear();
	}

	// Clears the entire elements from the linkedlist
	void clear() {
		// This clears the list until head is null meaning there is nothing in the list.
		while (head != nullptr) {
			Node<T>* temp = head;
			head = head->next;
			delete temp;
		}
	}

	// THis will gets the data and insert the data at the end of the linkedlist.
	void insert(const T& data) {
		Node<T>* newNode = new Node<T>(data);

		// If the linkedlist is empty, it will make the head be the data that was inserted
		if (!head) {
			head = newNode;
			return;
		}

		// Goes to the end of the list
		Node<T>* current = head;
		while (current->next) {
			current = current->next;
		}

		// After going to the end, it will insert the new node to the very back of the linkedlist.
		current->next = newNode;
	}

	// Gets head and return head of the linkedlist. 
	Node<T>* getHead() const {
		return head;
	}
	
	//set the inserted 'newHead' data and set it as the head.
	void setHead(Node<T>* newHead) {
		head = newHead;
	}
};
