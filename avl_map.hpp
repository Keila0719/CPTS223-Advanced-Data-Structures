#pragma once

#include "avl_node.hpp"
#include "iterator.hpp"
#include <list>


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
