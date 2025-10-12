[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/sWYTrMDR)

USZips:
    https://simplemaps.com/data/us-zips

How to run the code:
    1.	Open WSL: If you don't have WSL, follow the Microsoft guide to install WSL.
    2.	Clone GitHub Repository: run the following in WSL
        a.	git clone https://github.com/WSU-CPTS-223/pa2-avl-map-Keila0719.git
        b.	Navigate into the cloned folder: cd repo-name
    3.	Install Build Tools: run the following in WSL to install the build tool.
        a.	Sudo apt update
        b.	Sudo apt install build-essential git
    4. Change directory into the project folder
    5. Run : make
    6. Run the Program : ./main


Discription:    
        Implement an AVL node class to store key-value pairs. Make three function; insertion, deletion, and lookup and make 
        sure the tree is balanced while running the functions. Later get random 1000+ zip value and compare the avl_map and 
        std::map's elapsed time when doing lookup and print out the elapsed time. 



In a README file, analyze and confirm that: 
    • Your implementation supports logarithmic insertion and lookup 
            My AVL-tree supports logarithmic, O(log n), insertion and lookup because the tree is automatically rotated and rebalanced as we insert and erase nodes. Each node stores its height and balance values, and this is used to know if the rotation is needed. When the balance factor is greater than or equal to 1 or less than or equal to -1, it will do the appropriate rotation. When doing the lookup function, the tree can navigate itself by looking at the left and right values and go to the corresponding path depending on if the finding value is less than or greater than the current node. By always rotating and rebalancing the tree, AVL-tree allows us to have a logarithmic insertion and lookup.

    • Explain how AVL tree operations maintain logarithmic performance 
            This AVL tree operation maintains logarithmic performance by balancing the tree as the elements are inserted or erased. The balance is accomplished by keeping track of each node’s height and balance. As also mentioned in the previous question’s answer, the rotation happens when the balance factor is greater than or equal to 1, or less than or equal to -1. This will allow the program to automatically rotate the tree with the corresponding rotation. The balanced is checked every time we insert or erase a node and re-balanced if needed. By keeping track of height and calculating for the balance value, it helps the tree to be balanced, and this allows the AVL tree operations to maintain logarithmic performance. 

    • Compare avl_map performance with std::map and discuss trade-offs 
            Avl_map:
                    Avl_map operations maintain logarithmic performance and making sure the tree is strictly balanced. Avl_maps are always balanced. This allows us to be able to do a faster lookup than std::map. This makes avl_map very useful when we need to do frequent lookups but because it is always balanced, there are frequent rotations when insertion or deletion is happening which makes the insertion and erasing time slightly slower than std::map.

            Std::map:
                    Std::map operations maintain logarithmic performance. Unlike avl_map their balance isn’t as strict as avl_map and does less rotation. Since std::map isn’t as strictly balanced, it     slightly takes more time to lookup nodes. However, since they do less rotations, it does better with inserting and erasing nodes. This makes std::map useful when we need to do frequent insertion and erasing. 
