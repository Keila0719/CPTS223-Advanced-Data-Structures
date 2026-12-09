#pragma once
#include "LinkedList.hpp"
#include "Questions.hpp"

#include <string>

class Commands {
private:
    LinkedList<Questions> questionsList;

public:
    Commands(){}
    ~Commands(){}

    void loadQuestions();
    int questions();
    void addCommand();
    void displayAllCommands();
    void removeCommand();
    void save();
    void reset();
};
