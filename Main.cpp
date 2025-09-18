/*
Programmer: Keila Holcombe
Assignment: PA1
Class: CPT223 Fall 2025
Date: 9-11-2025
Discription:	Create a 20 multiple choice question game about Linux commands. For each question they get correct, they get from
				1-3 points and their total will be added. At the end, the user will be placed in the leaderboard and the top three
				player will be displayed. The user has the option to add or remove commands and also be able to see the whole display
				of the commands. At the end, they can save and exit the game.
*/

/*
Design and Implementation Reflection:
	Linked list:
		Advantage: One advantage of using a linked list for this problem is that it provides dynamic memory allocation. This allows us 
				   to easily add and remove commands and players from the list. Removing elements is easier with a linked list since we 
				   don't need to shift all other elements, and adding is simpler because we don't need to re-size the list.

		Disadvantage: One disadvantage of using a linked list is that it takes more time to access elements compared to arrays or vectors. 
					  This is because, in a linked list, we need to traverse each element to reach a spicific element. As a result, access 
					  operation have the time complexity of O(n) in the worst case senerio.

*/
#include "Game.hpp"

int main() { 
	Game game;
	// Display the menu
	game.displayMenu();
}