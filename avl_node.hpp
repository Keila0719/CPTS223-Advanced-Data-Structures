#pragma once
#ifndef AVL_NODE
#define AVL_NODE

#include <iostream>
#include <stack>
#include <utility>
#include <fstream>
#include <string>
#include <map>

using namespace std;


template<typename Key, typename Value>

class avl_node{
    public:
        avl_node();
        avl_node(const Key& newKey, const Value& newValue) : key(newKey), value(newValue), mpLeft(nullptr), mpRight(nullptr), height(1) {};
        
        void setKey(Key& key);
        void setValue(Value& value);
        void setLeftPtr(avl_node* newLeftPtr);
        void setRightPtr(avl_node* newRightPtr);

        Key getKey() const;
        Value getValue() const;
        avl_node *getLeftPtr() const;
        avl_node *getRightPtr() const;

    private:
        Key key;
        Value value;
        avl_node* mpLeft;
        avl_node* mpRight;
};

#endif