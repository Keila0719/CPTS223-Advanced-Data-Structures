#include "avl_node.hpp"

template<typename Key, typename Value>
class iterator{
public:
    iterator(avl_node<Key, Value>* root);
    iterator& operator++();
    pair<const Key&, Value&> operator*();

private:
    avl_node<Key, Value>* current;
    stack<avl_node*> traversal_stack;
};