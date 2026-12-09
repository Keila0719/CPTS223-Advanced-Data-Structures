#pragma once

#include "avl_node.hpp"
#include <list>
#include <algorithm>
using std::pair;

template<typename Key, typename Value>
class avl_map{
public:
    // Inner class iterator
    class iterator{
        public:
        // Constructor
        iterator(avl_node<Key, Value>* node):currentNode(node){}
        iterator(const iterator& copyIterator):currentNode(copyIterator.currentNode){}
        // Destructor
        ~iterator(){}
        
        avl_node<Key, Value>* getCurrentNode(void) const;
        void setCurrentNode(avl_node<Key, Value>* newCurrentNode);
        pair<Key, Value>& operator*(void)const{
            return std::make_pair(currentNode->getKey(), currentNode->getValue());
        }
        
        pair<Key, Value>* operator->()const{
            return new std::pair<Key, Value>(currentNode->getKey(), currentNode->getValue());
        }

        bool operator==(const iterator& other) const {
            return this->currentNode == other.currentNode;
        }

        bool operator!=(const iterator& other) const{
            return this->currentNode != other.currentNode;
        }

        iterator& operator++(); 
        iterator operator++(int); 

        private:
        avl_node<Key, Value>* currentNode;
    };

    // Constructor
    avl_map(); 
    // Destructor
    ~avl_map(); 

    // Inserts key-value pair 
    void insert(const Key& key, const Value& value); 
    // Removes key-value pair 
    void erase(const Key& key); 
    
    class iterator;
    // Returns an iterator 
    iterator find(const Key& key); 
    iterator begin();
    iterator end();

private:
    avl_node<Key, Value>* root; 

    avl_node<Key,Value>* insertMap(avl_node<Key,Value>* node, const Key& key, const Value& value);
    avl_node<Key,Value>* eraseMap(avl_node<Key,Value>* node, const Key& key);
    avl_node<Key,Value>* findMap(avl_node<Key,Value>* node, const Key& key);

    avl_node<Key, Value>* leftRotate(avl_node<Key,Value>* node);
    avl_node<Key, Value>* rightRotate(avl_node<Key,Value>* node);
    
    int getHeight(avl_node<Key,Value>* node);
    int getBalance(avl_node<Key,Value>* node);
    
    void updateHeight(avl_node<Key,Value>* node);
    void destroy(avl_node<Key,Value>* node);
};

//Constructor
template<typename Key, typename Value>
avl_map<Key, Value>::avl_map() : root(nullptr){}

// Destructor
template<typename Key, typename Value>
avl_map<Key, Value>::~avl_map(){
    destroy(root);
}

// Accessor to the private insert function: Inserts key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::insert(const Key& key, const Value& value){
    // Accessing the private insert function
    // When we added a node, there might been a re-balancing so update root
    root = insertMap(root, key, value);
}

// Accessor to the private insert function: Removes key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::erase(const Key& key){
    // Accessing the private erase function
    // When we erasing a node, there might been a re-balancing so update root
    root = eraseMap(root, key);
}

// Accessor to the private insert function: Returns an iterator
template<typename Key, typename Value>
typename avl_map<Key, Value>::iterator avl_map<Key, Value>::find(const Key& key) {
    return iterator(findMap(root, key));
} 

// Gets the first element
template<typename Key, typename Value>
typename avl_map<Key, Value>::iterator avl_map<Key, Value>::begin(){
    avl_node<Key, Value>* current = root;
    //go to the very left, the smallest value
    while(current -> mpLeft){
        current = current->mpLeft;
    }
    current = current->mpLeft;
    return iterator(current);
}

// gets the end element
template<typename Key, typename Value>
typename avl_map<Key, Value>::iterator avl_map<Key, Value>::end(){
    return iterator(nullptr);
}

// Private functions
// This function will insert the new information into their corresponding spot recursively and balance the tree if needed
template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key, Value>::insertMap(avl_node<Key,Value>* node, const Key& key, const Value& value){
    // If current node is empty, we will return and insert the new informations there
    if(node == nullptr){
        return new avl_node<Key, Value>(key, value);
    }   

    // Checking if where the node goes to the right or left
    if(key < node->getKey()){ // if the key is less than current node key, we will recursive with left node
        node->setLeft(insertMap(node->getLeft(), key, value)); 

    }else if(key > node->getKey()){ // if the key is greater than current knode ey, we will recursive with right node
        node->setRight(insertMap(node->getRight(), key, value));

    }else{ // if there is a duplicate return the current node and randomly select a different ZIP code
        node->setValue(value);
        return node;
    }

    // Increase height
    //Making a variable to hold height. This is important because if it returns a nullptr, it will be instead be an 0
    int leftHeight = node->getLeft() ? node->getLeft()->getHeight() : 0;
    int rightHeight = node->getRight() ? node->getRight()->getHeight() : 0;

    // calculate the current height
    node->setHeight(1 + std::max(leftHeight, rightHeight));
    // Calculate the current balance
    node->setBalance(leftHeight - rightHeight);

    // Rebalance the tree if needed
    // 1 = left subtree is taller, -1 = right subtree is taller
    if(node->getBalance() > 1){ // This means the left tree is taller
        // We will check if it's a left-right or left-left situation
        if(key < node->getLeft()->getKey()){ // This will be left-left situation
            return rightRotate(node);

        }else if(key > node->getLeft()->getKey()){ // This will be left-right situation
            node->setLeft(leftRotate(node->getLeft()));
            return rightRotate(node);

        }
    }else if(node->getBalance() < -1){ // This means the right tree is taller
        // We will check if it's a right-right or right-left situation
        if(key < node->getRight()->getKey()){ // This will be right-left situation
            node->setRight(rightRotate(node->getRight()));
            return leftRotate(node);

        }else if(key > node->getRight()->getKey()){ // This will be right-right situation
            return leftRotate(node);
        }
    }
    return node;
}

// THis function will recursivelydelete the key-value pair and balance the tree after 
template<typename Key, typename Value>
avl_node<Key,Value>* avl_map<Key,Value>::eraseMap(avl_node<Key,Value>* node, const Key& key){
    // If the node is empty, it will return nullptr
    if(!node){
        return nullptr;
    }

    // Find the node with the same key
    if(key < node->getKey()){
        node->setLeft(eraseMap(node->getLeft(), key));
    }else if(key > node->getKey()){
        node->setRight(eraseMap(node->getRight(), key));
    }else{  // When key = node->key, when we find the same key node
        // We will check if this node has 0, 1, or 2 childnode
        if(!node->getRight() && node->getLeft()){
            // This means only left childnode exists
            // create a temp node so we can still return the childnode after deleting
            avl_node<Key, Value>* tempNode = node->getLeft();
            delete(node);
            return tempNode;
        }else if (!node->getLeft() && node->getRight()){
            // This means only right childnode exists
            // create a temp node so we can still return the childnode after deleting
            avl_node<Key, Value>* tempNode = node->getRight();  
            delete(node);
            return tempNode;
        }else if (!node->getRight() && !node->getLeft()){
            // This means it has no child node
            // so simply delete the current node
            delete(node); 
            return nullptr; 
        }else{ 
            // This means it has two child node
            // When we have two child node, we will replace it's erased node using the next smallest node
            avl_node<Key, Value>* tempNode = node->getLeft();
            // The next smallest node is placed at the very right of the left child so loop unitl it reaches the very right
            while (tempNode->getRight()){
                tempNode = tempNode->getRight();
            }
            // Replace the information with the next smallest node
            node->setKey(tempNode->getKey());
            node->setValue(tempNode->getValue());
            // After transfering the information, we will delete the next smallest node
            node->setLeft(eraseMap(node->getLeft(), tempNode->getKey()));
        } 
    }

    // update the current height
    updateHeight(node);
    //Making a variable to hold height. This is important because if it returns a nullptr, it will be instead be an 0
    int leftHeight = node->getLeft() ? node->getLeft()->getHeight() : 0;
    int rightHeight = node->getRight() ? node->getRight()->getHeight() : 0;
    // Calculate the current balance
    node->setBalance(leftHeight - rightHeight);

    // Rebalance the tree if needed
    // 1 = left subtree is taller, -1 = right subtree is taller
    if(node->getBalance() > 1){ // This means the left tree is taller
        // We will check if it's a left-right or left-left situation
        if(0 <= node->getLeft()->getBalance()){ // This will be left-left situation
            return rightRotate(node);

        }else { // This will be left-right situation
            node->setLeft(leftRotate(node->getLeft()));
            return rightRotate(node);

        }
    }else if(node->getBalance() < -1){ // This means the right tree is taller
        // We will check if it's a right-right or right-left situation
        if(0 >= node->getRight()->getBalance()){ // This will be right-right situation
            return leftRotate(node);

        }else { // This will be right-left situation
            
            node->setRight(rightRotate(node->getRight()));
            return leftRotate(node);
        }
    }
    return node;
}

//THis function will recursively find the node with the same key value
template<typename Key, typename Value>
avl_node<Key,Value>* avl_map<Key,Value>::findMap(avl_node<Key, Value>* node, const Key& key){
    // If the node is empty, meaning couldn't find the node
    if(node == nullptr){
        // return nullptr indicating we couldn't find the node
        return nullptr;
    }

    // If node isn't found keep looking for the specific node recursively
    if(key < node->getKey()){
        // Recursivly finding by going to the left node
        return findMap(node->getLeft(), key);

    }else if(key > node->getKey()){
        // Recursivly finding by going to the right node
        return findMap(node->getRight(), key);

    }else{ // If found, return the node
        return node;
    }    
}

// THis is used to do the left rotation
template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key,Value>::leftRotate(avl_node<Key, Value>* node){
    // Create a new node where it holds the left node
    // And re-organize the nodes so it can do the left rotation
    avl_node<Key,Value>* currentNode = node->getRight();
    node->setRight(currentNode->getLeft());
    currentNode->setLeft(node);

    // Update the height for both node
    updateHeight(node);
    updateHeight(currentNode);
    // return the organized node
    return currentNode;
}

// this is used to do the right rotation
template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key,Value>::rightRotate(avl_node<Key, Value>* node){
    // Create a new node where it holds the right node
    // And re-organize the nodes so it can do the left rotation
    avl_node<Key, Value>* currentNode = node->getLeft();
    node->setLeft(currentNode->getRight());
    currentNode->setRight(node);

    // Update the height for both node
    updateHeight(node);
    updateHeight(currentNode);

    // return the organized node
    return currentNode;
}

// return the height of current node so we can get the information
template<typename Key, typename Value>
int avl_map<Key,Value>::getHeight(avl_node<Key, Value>* node){
    return node->getHeight();
}

// return the balance of current node so we can get the information
template<typename Key, typename Value>
int avl_map<Key,Value>::getBalance(avl_node<Key, Value>* node){
    return node->getBalance();
}

// Updating the current node height.
template<typename Key, typename Value>
void avl_map<Key,Value>::updateHeight(avl_node<Key, Value>* node){
    // if node is empty, return
    if(!node){
        return;
    }
    
    // Get the height of the left. If the node is nullptr, it will give 0
    int leftHeight = node->getLeft() ? node->getLeft()->getHeight() : 0;
    // Get the height of the right. If the node is nullptr, it will give 0
    int rightHeight = node->getRight() ? node->getRight()->getHeight() : 0;
    
    // The height is found by max of right and left + 1 so making two int variable to find each height
    node->setHeight(std::max(leftHeight, rightHeight) + 1);
}

// This will delete all nodes that is lower than the current node in the tree
template<typename Key, typename Value>
void avl_map<Key,Value>::destroy(avl_node<Key, Value>* node){
    // if node is empty, meaning it reached the leafnode, it will end the recursive
    if(node == nullptr){
        return;
    }

    // it will recursive until it reaches the end
    destroy(node->getLeft());
    destroy(node->getRight());

    // When it reches the end, the leadnode, it will start delete it's node
    delete(node);
}