#pragma once
#include <string>
using std::string;

struct Player {
	string name;
	int score;

	Player() : name(""), score(0) {}
	Player(const string& newName, int newScore) : name(newName), score(newScore) {}
};


