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

        void setLeft(avl_node<Key, Value>* newNode);
        void setRight(avl_node<Key, Value>* newNode);
        void setKey(const Key& newKey);
        void setValue(const Value& newValue);
        void setHeight(int newHeight);
        void setBalance(int newBalance);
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

template <typename Key, typename Value>
inline void avl_node<Key, Value>::setLeft(avl_node<Key,Value>* newNode)
{
    this->mpLeft = newNode;
}

template <typename Key, typename Value>
inline void avl_node<Key, Value>::setRight(avl_node<Key, Value> *newNode)
{
    this->mpRight = newNode;
}

template <typename Key, typename Value>
inline void avl_node<Key, Value>::setKey(const Key &newKey)
{
    this->key = newKey;
}

template <typename Key, typename Value>
inline void avl_node<Key, Value>::setValue(const Value &newValue)
{
    this->value = newValue;
}

template <typename Key, typename Value>
inline void avl_node<Key, Value>::setHeight(int newHeight)
{
    this->height = newHeight;
}

template <typename Key, typename Value>
inline void avl_node<Key, Value>::setBalance(int newBalance)
{
    this->balance = newBalance;
}

template <typename Key, typename Value>
inline avl_node<Key,Value>* avl_node<Key, Value>::getLeft()
{
    return mpLeft;
}

template <typename Key, typename Value>
inline avl_node<Key,Value>* avl_node<Key, Value>::getRight()
{
    return mpRight;
}

template <typename Key, typename Value>
inline Key avl_node<Key, Value>::getKey()
{
    return key;
}

template <typename Key, typename Value>
inline Value avl_node<Key, Value>::getValue()
{
    return value;
}

template <typename Key, typename Value>
inline int avl_node<Key, Value>::getHeight()
{
    return height;
}

template <typename Key, typename Value>
inline int avl_node<Key, Value>::getBalance()
{
    return balance;
}
