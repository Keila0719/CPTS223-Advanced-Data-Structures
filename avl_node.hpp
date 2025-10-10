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
        avl_node();
        avl_node(const Key& newKey, const Value& newValue) : key(newKey), value(newValue), mpLeft(nullptr), mpRight(nullptr), height(1) {};

        

    private:
        Key key;
        Value value;
        int height;
        int balance;
        avl_node* mpLeft;
        avl_node* mpRight;
};
