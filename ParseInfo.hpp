#pragma once
#include "avl_map.hpp"
#include "uscity.hpp"

#include <iostream>
#include <stack>
#include <utility>
#include <fstream>
#include <string>
#include <map>

using namespace std;
using std::list;
using std::map;

class  parseInfo{    
    public:
    void parse(ifstream& file, avl_map<int, uscity>& avl_map, map<int, uscity>& map, list<int>& zipList); 
};