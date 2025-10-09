#include "avl_node.hpp"
#include "iterator.hpp"

#ifndef AVL_MAP
#define AVL_MAP

template<typename Key, typename Value>
class avl_map{
public:
    avl_map();
    ~avl_map();
    void insert(const Key& key, const Value& value);   // Inserts key-value pair 
    void erase(const Key& key);                        // Removes key-value pair 
    iterator find(const Key& key);                     // Returns an iterator 

private:
    avl_node* root; 
    
};
#endif