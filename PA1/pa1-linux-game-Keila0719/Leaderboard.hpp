#pragma once
#include "LinkedList.hpp"
#include "Node.hpp"
#include "Player.hpp"

using std::string;
class Leaderboard {
private:
	LinkedList <Player> playersList;
	
public:
	Leaderboard() {}
	~Leaderboard() {}

	void loadFromFile();
	void update(const string& name, int score);
	void displayTopThree() const;
	void save();
};