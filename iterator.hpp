#include "avl_node.hpp"

class iterator{
public:
    iterator(avl_node* root);
    iterator& operator++();
    pair<const Key&, Value&> operator*();

private:
    avl_node* current;
    stack<avl_node*> traversal_stack;
};