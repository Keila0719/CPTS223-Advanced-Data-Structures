#pragma once

#include "avl_node.hpp"
#include "iterator.hpp"
#include <list>
#include <algorithm>


template<typename Key, typename Value>
class avl_map{
public:
    // Constructor
    avl_map(); 
    // Destructor
    ~avl_map(); 

    void insert(const Key& key, const Value& value); // Inserts key-value pair 
    void erase(const Key& key); // Removes key-value pair 
    
    class iterator;
    iterator find(const Key& key); // Returns an iterator 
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
    node->setHeight(1 + std::max(node->getLeft()->getHeight(), node->getRight()->getHeight()));
    
    // Get the valance value. 1 = left subtree is taller, -1 = right subtree is taller
    int balance = getBalance(node);

    // Rebalance the tree if needed
    if(balance == 1){ // This means the left tree is taller
        // We will check if it's a left-right or left-left situation
        if(key < node->getKey()){ // This will be left-left situation
            return rightRotate(node);

        }else if(key > node->getKey()){ // This will be left-right situation
            node->setLeft(leftRotate(node->getLeft()));
            return rightRotate(node);

        }
    }else if(balance == -1){ // This means the right tree is taller
        // We will check if it's a right-right or right-left situation
        if(key < node->getKey()){ // This will be right-left situation
            node->setRight(rightRotate(node->getRight()));
            return leftRotate(node);

        }else if(key > node->getKey()){ // This will be right-right situation
            return leftRotate(node);
        }
    }
    return node;
}

// delete the key-value pair inserted and balance the tree after 
template<typename Key, typename Value>
avl_node<Key,Value>* avl_map<Key,Value>::eraseMap(avl_node<Key,Value>* node, const Key& key){
    // If the node is empty, it will return nullptr
    if(!node){
        return nullptr;
    }
    // Find the node with the same key
    if(key < node->key){
        node->mpLeft = eraseMap(node->mpLeft, key);
    }else if(key > node->key){
        node->mpRight = eraseMap(node->mpRight, key);
    }else{  // When key = node->key, when we find the same key node
        // We will check if this node has 0, 1, or 2 childnode
        if(!node->mpRight && node->mpLeft){
            // This means only left childnode exists
            // create a temp node so we can still return the childnode after deleting
            avl_node<Key, Value>* tempNode = node->mpLeft;
            delete(node);
            return tempNode;
        }else if (!node->mpLeft && node->mpRight){
            // This means only right childnode exists
            // create a temp node so we can still return the childnode after deleting
            avl_node<Key, Value>* tempNode = node->mpRight;  
            delete(node);
            return tempNode;
        }else if (!node->mpRight && !node->mpLeft){
            // This means it has no child node
            // so simply delete the current node
            delete(node); 
            return nullptr; 
        }else{ 
            // This means it has two child node
            // When we have two child node, we will replace it's erased node using the next smallest node
            avl_node<Key, Value>* tempNode = node->mpLeft;
            // The next smallest node is placed at the very right of the left child so loop unitl it reaches the very right
            while (tempNode->mpRight){
                tempNode = tempNode->mpRight;
            }
            // Replace the information with the next smallest node
            node->key = tempNode->key;
            node->value = tempNode->value;
            // After transfering the information, we will delete the next smallest node
            node->mpLeft = eraseMap(node->mpLeft, tempNode->key);
        } 
    }

    updateHeight(node);
    // get the balance
    int balance = getBalance(node);

    //we will balance the tree if needed
    // Check if the right or left is taller
    if(balance > 1){ // This means the left tree is taller
        // We will check if it's a left-right or left-left situation
        if(getbalance(node->left) >= 0){ // This will be left-left situation
            return rightRotate(node);

        }else if(getbalance(node->left) < 0){ // This will be left-right situation
            node->mpLeft = leftRotate(node->mpLeft);
            return rightRotate(node);

        }
    }else if(balance < -1){ // This means the right tree is taller
        // We will check if it's a right-right or right-left situation
        if(getbalance(node->left) <= 0){ // This will be right-left situation
            node->mpRight = rightRotate(node->mpRight);
            return leftRotate(node);

        }else if(getbalance(node->left) > 0){ // This will be right-right situation
            return leftRotate(node);
        }
    }
    return node;
}

template<typename Key, typename Value>
avl_node<Key,Value>* avl_map<Key,Value>::findMap(avl_node<Key, Value>* node, const Key& key){
    // If the node is empty, meaning couldn't find the node
    if(node == nullptr){
        // return nullptr indicating we couldn't find the node
        return nullptr;
    }

    // If node isn't found keep looking for the specific node recursively
    if(key < node->key){
        findMap(node->mpLeft, key);

    }else if(key > node-> key){
        findMap(node->mpRight, key);

    }else{ // If found, return the node
        return node;
    }    
}

// THis is used to do the left rotation
template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key,Value>::leftRotate(avl_node<Key, Value>* node){
    // Create a new node where it holds the left node
    // And re-organize the nodes so it can do the left rotation
    avl_node<Key,Value>* currentNode = node->mpleft;
    node->mpLeft = currentNode->mpRight;
    currentNode->right = node;

    // Update the height for both node
    updateHeight(node);
    updateHeight(currentNode);

    // return the organized node
    return node;
}

template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key,Value>::rightRotate(avl_node<Key, Value>* node){
    // Create a new node where it holds the right node
    // And re-organize the nodes so it can do the left rotation
    avl_node<Key, Value>* currentNode = node->mpRight;
    node->mpRight = currentNode->mpLeft;
    currentNode->left = node;

    // Update the height for both node
    updateHeight(node);
    updateHeight(currentNode);

    // return the organized node
    return node;
}

// return the height of current node so we can get the information
template<typename Key, typename Value>
int avl_map<Key,Value>::getHeight(avl_node<Key, Value>* node){
    return node->height;
}

// return the balance of current node so we can get the information
template<typename Key, typename Value>
int avl_map<Key,Value>::getBalance(avl_node<Key, Value>* node){
    return node->balance;
}

// Updating the current node height.
template<typename Key, typename Value>
void avl_map<Key,Value>::updateHeight(avl_node<Key, Value>* node){
    // if node is empty, return
    if(!node){
        return;
    }
    // The height is found by max of right and left + 1 so making two int variable to find each height
    int rightHeight = getHeight(node->mpRight);
    int leftHeight = getHeight(node->mpLeft);
    int currentHeight = std::max(rightHeight, leftHeight) + 1;

    // Update the height
    node->height = currentHeight;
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