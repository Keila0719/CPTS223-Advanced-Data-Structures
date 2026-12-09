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
Discription:    Implement an AVL node class to store key-value pairs. Make three function; insertion, deletion, and lookup and make 
                sure the tree is balanced while running the functions. Later get random 1000+ zip value and compare the avl_map and 
                std::map's elapsed time when doing lookup and print out the elapsed time.

Analyze and confirm that: 
• Your implementation supports logarithmic insertion and lookup 
        My AVL-tree supports logarithmic, O(log n), insertion and lookup because the tree is automatically rotated and rebalanced 
        as we insert and erase nodes. Each node stores its height and balance values, and this is used to know if the rotation is 
        needed. When the balance factor is greater than or equal to 1 or less than or equal to -1, it will do the appropriate rotation. 
        When doing the lookup function, the tree can navigate itself by looking at the left and right values and go to the corresponding 
        path depending on if the finding value is less than or greater than the current node. By always rotating and rebalancing the 
        tree, AVL-tree allows us to have a logarithmic insertion and lookup.

• Explain how AVL tree operations maintain logarithmic performance 
        This AVL tree operation maintains logarithmic performance by balancing the tree as the elements are inserted or erased. The 
        balance is accomplished by keeping track of each node’s height and balance. As also mentioned in the previous question’s answer, 
        the rotation happens when the balance factor is greater than or equal to 1, or less than or equal to -1. This will allow the 
        program to automatically rotate the tree with the corresponding rotation. The balanced is checked every time we insert or erase 
        a node and re-balanced if needed. By keeping track of height and calculating for the balance value, it helps the tree to be 
        balanced, and this allows the AVL tree operations to maintain logarithmic performance. 

• Compare avl_map performance with std::map and discuss trade-offs 
	    Avl_map:
                Avl_map operations maintain logarithmic performance and making sure the tree is strictly balanced. Avl_maps are always 
                balanced. This allows us to be able to do a faster lookup than std::map. This makes avl_map very useful when we need 
                to do frequent lookups but because it is always balanced, there are frequent rotations when insertion or deletion is 
                happening which makes the insertion and erasing time slightly slower than std::map.

	    Std::map:
                Std::map operations maintain logarithmic performance. Unlike avl_map their balance isn’t as strict as avl_map and does 
                less rotation. Since std::map isn’t as strictly balanced, it     slightly takes more time to lookup nodes. However, since 
                they do less rotations, it does better with inserting and erasing nodes. This makes std::map useful when we need to do 
                frequent insertion and erasing. 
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