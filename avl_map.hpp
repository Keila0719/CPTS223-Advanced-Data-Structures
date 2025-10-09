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
    avl_node<Key,Value>* erase(avl_node<Key,Value>* node, const Key& key, const Value& value);
    avl_node<Key,Value>* find(val_node<Key,Value>* node, const Key& key, const Value& value);

    avl_node* leftRotate(avl_node<Key,Value>* node);
    avl_node* rightRotate(avl_node<Key,Value>* node);
    
    int getHeight(avl_node<Key,Value>* node);
    int getBalance(avl_node<Key,Value>* node);
    Key getKey() const;
    Value getValue() const;
    avl_node *getLeftPtr() const;
    avl_node *getRightPtr() const;

    void setKey(Key& key);
    void setValue(Value& value);
    void setLeftPtr(avl_node<Key,Value>* newLeftPtr);
    void setRightPtr(avl_node<Key,Value>* newRightPtr);

    void updateHeight(avl_node<Key,Value>* node);
    void destroy(avl_node<Key,Value>* node);
};

#endif