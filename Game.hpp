#pragma once
#include "LinkedList.hpp"
#include "Commands.hpp"
#include "Leaderboard.hpp"
#include "Questions.hpp"


class Game {
private:
	Leaderboard leaderboard;
	Commands command;

public:
	string name;
	string description;
	int points;

	Game() : name("Untitled"), description("No description"), points(0) {}

	// Displays the menu so the user can choose their options
	void displayMenu();

	// Option 1: View the rules
	void viewRules();

	// Option 2: Start a new game
	void newGame();

	// Option 7: write the link list back to commands.csv, update
	void saveAndExit();

};