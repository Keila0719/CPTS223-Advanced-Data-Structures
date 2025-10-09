#include "avl_map.hpp"

//Constructor
template<typename Key, typename Value>
avl_map<Key, Value>::avl_map() : root(nullptr), node_count(0){}

// Destructor
template<typename Key, typename Value>
avl_map<Key, Value>::~avl_map(){
    destroy(root);
}

// Inserts key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::insert(const Key& key, const Value& value){
    // Accessing the private insert function
    root = insertNode(root, key, value);
}

template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key, Value>::insert(avl_node<Key,Value>* node, const Key& key, const Value& value){
    // if current node is empty, return the new node
    if(node == nullptr){
        return new avl_node<Key, Value>(key, value);
    }   

    
    if(key < node->key){ // if the key is less than current node key, we will recursive with left node
        node->left = insert(node->left, key, value);

    }else if(key > node->key){ // if the key is greater than current knode ey, we will recursive with right node
        node->right = insert(node->right, key, value);

    }else{ // if the key is the same as the current node key, we will 
        
    }
}


// Removes key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::erase(const Key& key){
       root = eraseNode(root, key);
}

template<typename Key, typename Value>
avl_node<Key,Value>* eraseNode(avl_node<Key,Value>* node, const Key& key, const Value& value);

// Returns an iterator
template<typename Key, typename Value>
typename avl_map<Key, Value>::iterator find(const Key& key){

} 

template<typename Key, typename Value>
avl_node<Key,Value>* findNode(val_node* node, const Key& key, const Value& value);

template<typename Key, typename Value>
typename avl_map<Key,Value>::iterator begin(){

}

template<typename Key, typename Value>
typename avl_map<Key,Value>::iterator end(){

}







template<typename Key, typename Value>
avl_node* leftRotate(avl_node* node);

template<typename Key, typename Value>
avl_node* rightRotate(avl_node* node);

template<typename Key, typename Value>
int getHeight(avl_node* node);

template<typename Key, typename Value>
int getBalance(avl_node* node);

template<typename Key, typename Value>
Key getKey() const;

template<typename Key, typename Value>
Value getValue() const;

template<typename Key, typename Value>
avl_node *getLeftPtr() const;

template<typename Key, typename Value>
avl_node *getRightPtr() const;

template<typename Key, typename Value>
void setKey(Key& key);

template<typename Key, typename Value>
void setValue(Value& value);

template<typename Key, typename Value>
void setLeftPtr(avl_node* newLeftPtr);

template<typename Key, typename Value>
void setRightPtr(avl_node* newRightPtr);

template<typename Key, typename Value>
void updateHeight(avl_node* node);

template<typename Key, typename Value>
void destroy(avl_node* node);