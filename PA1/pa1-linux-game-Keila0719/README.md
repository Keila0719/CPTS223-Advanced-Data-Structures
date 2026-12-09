[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/VG2osCMl)

How to run the code:
    1.	Open WSL: If you don't have WSL, follow the Microsoft guide to install WSL.
    2.	Clone GitHub Repository: run the following in WSL
        a.	git clone https://github.com/WSU-CPTS-223/pa1-linux-game-Keila0719.git
        b.	Navigate into the cloned folder: cd repo-name
    3.	Install Build Tools: run the following in WSL to install the build tool.
        a.	Sudo apt update
        b.	Sudo apt install build-essential git
    4. Change directory into the project folder
    5. Run : make
    6. Run the Program : ./main


Summary of the program:
    -	A 20-question multiple-choice game about Linux commands. For each question they get correct, they receive 1-3 points, and their total will be added. 	At the end, the user will be placed on the leaderboard, and the top three players will be displayed. The user has the option to add or remove commands and view the full list of commands. Ultimately, they can save and exit the game.


Design and Implementation Reflection:
	Linked list:
		Advantage: 
            o	One advantage of using a linked list for this problem is that it provides dynamic memory allocation. This allows us to easily add and remove commands and players from the list. Removing elements is easier with a linked list since we don't need to shift all other elements, and adding is simpler because we don't need to resize the list.

		Disadvantage: 
            o	One disadvantage of using a linked list is that it takes more time to access elements compared to arrays or vectors. This is because, in a linked list, we need to traverse each element to reach a specific element. As a result, access operations have the time complexity of O(n) in the worst-case scenario.


Array vs Linked List:
        o	In my program, I mainly used linked lists to keep track of commands and players. The reason for this decision is how easy it is to add and remove elements. 
        o	For commands, depending on the player's actions, commands are frequently added to or removed from the list. If I had used an array, this process would have been more difficult, since adding elements would require re-sizing the array, and removing elements would require shifting all other remaining elements.  A linked list avoids these steps; we just need to redirect pointers. To avoid these extra operations, I decided to use a linked list. 
        o	When keeping track of players' information, I also decided to use a linked list because I wanted to store not only the top three players' information, but all the players. (Since the assignment didn’t specify that only the top three players needed to be saved). By doing this, users can manually check their placement by viewing the leaderboard.csv file, which contains the full list of past players. When adding new players, I made sure to insert them in order of highest to lowest points, so that I could display the top three players more easily. Inserting player information in a specific order is more efficient with a linked list, since there’s no need to shift elements or resize the structure. 
        o	Therefore, to maintain both commands and players, I decided to use linked list because they make adding and removing elements easier and more efficient.
