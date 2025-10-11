#include <iostream>
#include <fstream>
#include "avl_map.hpp"
#include "avl_node.hpp"
#include "uscity.hpp"
#include "OtherFunctions.hpp"

using namespace std;
using std::map;
using std::list;

/*
Programmer: Keila Holcombe
Assignment: PA2
Class: CPT223 Fall 2025	
Date: 10-7-2025
Discription:	
*/
int main()
{
    avl_map<int, uscity> avlMap; 
    map<int, uscity> stlMap;
    // This is where I'm going to store randomly selected 1000+ zips
    list<int> zipList;
    list<int> randomZipList;
    
    // open file
    ifstream file("uszips.csv");

    // If the file didn't open, we will let the user know and exit
    if(!file.is_open()){
        cout << "File failed to open" << endl;
        return 1;
    }

    //1. Parse the CSV file and populate both maps
    //2. Extract all ZIP codes into a std::list
    // parse the information from the file and added them to each map and list
    OtherFunctions otherFunctions;
    otherFunctions.parse(file, avlMap, stlMap, zipList);

    
    // this is where we will save user input for the menu
    int answer;
    do {
        //Before anything starts we will load the leaderboard
        cout << "\n_________________________________MENU_________________________________\n" << endl;
        cout << "1. Benchmark Lookup Performance\n2. Insert\n3. Erase\n4. Find\n5. Exit\n" << endl;
        
        std::cin >> answer;
        cout << "\n______________________________________________________________________\n" << endl;
        switch (answer) {
        case 1:
           
            cout << "1. Benchmark Lookup Performance\n" << endl;
            //3. Randomly select 1000+ ZIP codes from the list
            // Get 1000+ random zip
            otherFunctions.randomZips(randomZipList, zipList);
            
            //4. Measure lookup performance for both maps
            otherFunctions.benchmarkLookup(avlMap, stlMap, randomZipList);
            break;
        case 2:
            cout << "2. Insert" << endl;
            otherFunctions.userInsert(avlMap);
            break;
        case 3:
            cout << "3. Erase" << endl;
            otherFunctions.userErase(avlMap);
            break; 
        
        case 4:
            cout << "4. Find" << endl;
            otherFunctions.userFind(avlMap);
            break;

        case 5:
            cout<<"5. Exit" << endl;
            break;
        default:
            std::cout << "Invalid choice. Please re-enter:\n";
            std::cin >> answer;
        }
    } while (answer != 5);

    return 0;
}