#include "avl_node.hpp"
#include "iterator.hpp"

#ifndef AVL_MAP
#define AVL_MAP

template<typename Key, typename Value>
class avl_map{
public:
    avl_map(); // Constructor
    ~avl_map(); // Destructor

    void insert(const Key& key, const Value& value); // Inserts key-value pair 
    void erase(const Key& key); // Removes key-value pair 
    class iterator;
    iterator find(const Key& key); // Returns an iterator 

    iterator begin();
    iterator end();

private:
    avl_node* root;

    avl_node<Key,Value>* insert(avl_node<Key,Value>* node, const Key& key, const Value& value);
    avl_node<Key,Value>* erase(avl_node<Key,Value>* node, const Key& key);
    avl_node<Key,Value>* find(avl_node<Key,Value>* node, const Key& key);

    avl_node<Key, Value>* leftRotate(avl_node<Key,Value>* node);
    avl_node<Key, Value>* rightRotate(avl_node<Key,Value>* node);
    
    int getHeight(avl_node<Key,Value>* node);
    int getBalance(avl_node<Key,Value>* node);

    void updateHeight(avl_node<Key,Value>* node);
    void destroy(avl_node<Key,Value>* node);
};

#endif