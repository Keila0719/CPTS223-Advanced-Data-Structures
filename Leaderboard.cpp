#include "Leaderboard.hpp"
#include "LinkedList.hpp"
#include "Node.hpp"
#include "Player.hpp"

// This will load the leaderboard.csv file and enter the information into player linkedlist. It will
// save their name and points.
void Leaderboard::loadFromFile() {

	ifstream file("Leaderboard.csv");
	string name;
	string currentLine;
	string score;

	if (!file.is_open()) {
		std::cout << "No leaderboard file is found. Creating a new file.\n" << std::endl;
		ofstream file("Leaderboard.csv");
		return;
	}

	//we are going through the file and inserting the data into linkedlist
	while (getline(file,currentLine)) {
		//seprating the data into name and score
		std::stringstream ss(currentLine);
		//getting the name until the comma, ignore the comma, we don't need that
		getline(ss, name, ',');
		//putting the rest of the sentence, which is the score 
		(ss) >> score;
		// Putting the information into player
		// Doing stoi to make the string into int since score is currently a string variable
		// Inserting each information into linkedlist from the back
		if (!score.empty() || score != "") {
			playersList.insert(Player{ name, std::stoi(score) });
		}
	}
	//once we are done loading the player data into linkedlist, we will close the file
	file.close();
}

// Add the new player's information, name and points, and update the file to be in order from greatest points to least points.
void Leaderboard::update(const string& name, int score) {
	Node<Player>* current = playersList.getHead();
	// Looking for where the new player should be placed.
	// This is from highest to lowest score
	// If the new user has the same points as another player, the new player will be placed below that player
	if(current != nullptr){	
		if (current->next != nullptr && current->next->data.score >= score) {
			current = current->next;
		}
		string n = name;
		//Inserting the new player in their correct spot
		Player p = { n, score };
		Node<Player>* newNode = new Node<Player>(p);
		newNode->next = current->next;
		current->next = newNode;
		}
	}

// This function will display only the top three points players to the user. 
void Leaderboard::displayTopThree() const {
	cout << "Top 3 Players:" << endl;
	Node <Player>* current = playersList.getHead();
	for (int i = 0; i < 3; i++) {
		if (current == nullptr) {
			break;
		}
		else {
			cout << "\t" << i + 1 << ". " << current->data.name << " : " << current->data.score << " points\n" << endl; 
			current = current->next;
		}
	}
}

// This function will save the current linked list back to the Leaderboard.csv file. 
void Leaderboard::save() {
	ofstream file("Leaderboard.csv");
	Node<Player>* current = playersList.getHead();
	while (current != nullptr) {
		file << current->data.name << "," << current->data.score << "\n";
		current = current->next;
	}
	file.close();
}