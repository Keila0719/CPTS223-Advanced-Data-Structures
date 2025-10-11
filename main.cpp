#include <iostream>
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

    //3. Randomly select 1000+ ZIP codes from the list
    // Get 1000+ random zip
    list<int> randomZipList;
    otherFunctions.randomZips(randomZipList, zipList);

    //4. Measure lookup performance for both maps
    //5. Compare the performance and summarize findings
    // this is where we will save user input for the menu
    int answer;
    do {
        //Before anything starts we will load the leaderboard
        cout << "\n_________________________________MENU_________________________________\n" << endl;
        cout << "1. Compare Insertion\n2. Compare Erase\n3. Compare Find\n4. Exit\n" << endl;
        
        std::cin >> answer;
        cout << "\n______________________________________________________________________\n" << endl;
        switch (answer) {
        case 1:
            cout << "1. Compare Insert" << endl;
            
            break;
        case 2:
            cout << "2. " << endl;

            break;
        case 3:
            cout << "3. " << endl;
            
            break; 
        
        case 4:
            break;
        default:
            std::cout << "Invalid choice. Please re-enter:\n";
            std::cin >> answer;
        }
    } while (answer != 4);

    return 0;
}