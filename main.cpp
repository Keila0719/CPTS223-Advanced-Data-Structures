#include <iostream>
#include "avl_map.hpp"
#include "avl_node.hpp"
#include "uscity.hpp"
#include "ParseInfo.hpp"


/*
Programmer: Keila Holcombe
Assignment: PA2
Class: CPT223 Fall 2025	
Date: 10-7-2025
Discription:	
*/
template<typename Key, typename Value>
int main(void)
{
    avl_map<Key, Value> avlMap;
    std::map<Key, Value> stlMap;
    // This is where I'm going to store randomly selected 1000+ zips
    std::list<Key> zipList;

    // open file
    ifstream file("uszips.csv");

    // If the file didn't open, we will let the user know and exit
    if(!file.is_open()){
        cout << "File failed to open" << endl;
        exit;
    }

    // parse the information from the file
    parseInfo(file, avlMap, stlMap, zipList);
    
}