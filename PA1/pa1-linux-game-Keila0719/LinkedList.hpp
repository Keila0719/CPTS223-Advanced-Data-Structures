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

	// This function will check it the 'remove' data exist in the linkedlist and if it does exist, it will remove it.
	// When it was successful with removing the data from the list, it will return true, if not return false.
	bool remove(string remove){
		Node<Questions>* current = this->getHead(); 
   		Node<Questions>* prev = nullptr;

		// Goign through the linkedlist until the end
		while (current != nullptr) {
			if (current->data.question == remove) {
				if(prev == nullptr){
					// This means that the node we wanted to remove was at the head so removing the head
					this->setHead(current->next);
				} else {
					// This means that the node wasn't at the head.
					prev->next = current->next;
				}
				delete current;
				return true; 
			}
			prev = current;
			current = current->next;
		}
		
		// After going through the linkedlist and when the remove wasn't found it will return false showing
		// that it wasn't able to remove the node.
    	prev = nullptr;
    	current = this->getHead();
		return false;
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
