#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <map>
#include <vector>
#include <algorithm>
#include <random>

using std::cin;
using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::string;
using std::getline;
using std::stringstream;
using std::string;

template<typename Key, typename Value>
class avl_node{
    public:
        avl_node():key(0), value(), height(0), balance(0), mpLeft(nullptr), mpRight(nullptr){};
        avl_node(const Key& newKey, const Value& newValue) : key(newKey), value(newValue), mpLeft(nullptr), mpRight(nullptr), height(1) {};

        //setters
        void setLeft(avl_node<Key, Value>* newNode);
        void setRight(avl_node<Key, Value>* newNode);
        void setKey(const Key& newKey);
        void setValue(const Value& newValue);
        void setHeight(int newHeight);
        void setBalance(int newBalance);

        //getters
        avl_node<Key,Value>* getLeft();
        avl_node<Key,Value>* getRight();
        Key getKey();
        Value getValue();
        int getHeight();
        int getBalance();

    private:
        Key key;
        Value value;
        int height;
        int balance;
        avl_node* mpLeft;
        avl_node* mpRight;
};

// sets the left node with the newnode inserted
template <typename Key, typename Value>
inline void avl_node<Key, Value>::setLeft(avl_node<Key,Value>* newNode)
{
    this->mpLeft = newNode;
}

// sets the right node with the newnode inserted
template <typename Key, typename Value>
inline void avl_node<Key, Value>::setRight(avl_node<Key, Value> *newNode)
{
    this->mpRight = newNode;
}

// sets the key with the new key inserted
template <typename Key, typename Value>
inline void avl_node<Key, Value>::setKey(const Key &newKey)
{
    this->key = newKey;
}

// sets the value with the new value inserted
template <typename Key, typename Value>
inline void avl_node<Key, Value>::setValue(const Value &newValue)
{
    this->value = newValue;
}

// sets the height with the new height inserted
template <typename Key, typename Value>
inline void avl_node<Key, Value>::setHeight(int newHeight)
{
    this->height = newHeight;
}

// sets the balance with the new balance inserted
template <typename Key, typename Value>
inline void avl_node<Key, Value>::setBalance(int newBalance)
{
    this->balance = newBalance;
}

// returns the left node
template <typename Key, typename Value>
inline avl_node<Key,Value>* avl_node<Key, Value>::getLeft()
{
    return mpLeft;
}

// returns the right node
template <typename Key, typename Value>
inline avl_node<Key,Value>* avl_node<Key, Value>::getRight()
{
    return mpRight;
}

// returns the current node key value
template <typename Key, typename Value>
inline Key avl_node<Key, Value>::getKey()
{
    return key;
}

// returns the current node value
template <typename Key, typename Value>
inline Value avl_node<Key, Value>::getValue()
{
    return value;
}

// returns the current node height
template <typename Key, typename Value>
inline int avl_node<Key, Value>::getHeight()
{
    return height;
}

// returns the current node balance
template <typename Key, typename Value>
inline int avl_node<Key, Value>::getBalance()
{
    return balance;
}
