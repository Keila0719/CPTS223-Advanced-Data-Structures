#pragma once
#include <string>
using std::string;

struct Questions {
	string question;
	string description;
	int points;
	bool used;

	Questions() : question(""), description(""), points(0), used(false) {};
	Questions(string& newQuestion, string& newDescription, int newPoints, bool newUsed ): question(newQuestion), description(newDescription), points(newPoints), used(newUsed) {};
};


