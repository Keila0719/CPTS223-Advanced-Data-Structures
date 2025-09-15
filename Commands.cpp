#include "Commands.hpp"
#include "LinkedList.hpp"
#include "Node.hpp"

// This function will load the commands from the commands.csv file and store them in a linked list.
// It will take the command name, description, and points from the file.
void Commands::loadQuestions() {


    string currentLine;
    string command;
    string trash;
    string description;
    string score;
    ifstream file("Commands.csv");
    if (file.is_open() == false) {
        std::cout << "No command file is found. Creating a new file.\n" << std::endl;
        ofstream file("Commands.csv");
        return;
    }

    // We are going through the file and inserting the data into linkedlist
    while (getline(file, currentLine)) {
        // Seprating the data into name and score
        stringstream ss(currentLine);
        // Getting the command until the comma, ignore the comma, we don't need that
        getline(ss, command, ',');
        // Getting the description until the comma, ignore the comma, we don't need that
        getline(ss, description, ',');
        description.erase(0, 1); // remove first quote
        description.pop_back(); // remove last quote
        // Putting the rest of the sentence, which is the score 
        (ss) >> score;
        // Putting the information into player
        // Doing stoi to make the string into int since score is currently a string variable
        // THe last bool variable is going to be used to ckeck if the question has been asked already
        if (!score.empty() || score != "") {
            int points = std::stoi(score);
            Questions q = { command, description, points, false };
            //inserting each information into linkedlist using the insert function.
            //THis function will insert information into linkedlist highest score as the head and lowest at the tail
            questionsList.insert(q);
        }
    }
    //once we are done loading the player data into linkedlist, we will close the file
    file.close();
}

// Asks 20 questions to the user and allow them to choose from three choices.
// The questions will be taken from the commands.csv file and tracks the points
// for each questions they get correct. At the end returns the total points they earned.
int Commands::questions() {
    //To make the random number be randomly generated each time
    srand(static_cast<unsigned int>(time(0)));
    // First we will find out how many questions are in the linked list
    int index = 0;
    int point = 0;
    //We are looking how many questions are in the linked list
    Node<Questions>* current = questionsList.getHead();
    while (current != nullptr) {
        current = current->next;
        index++;
    }
    int max = 20;
    if (index < 20) {
        cout << "There are only " << index << " questions in the list. You need at least 20 questions to play a game\nTo play please add more commands to have at least 20 questions in the list\n You can do that by selecting 'Add Command' from the menu.\n" << endl;
        return -1;
    }
    // We are going to loop until 20 questions are shown to the player
    for (int i = 0; i < max; i++) {
        current = questionsList.getHead();
        // Get a random number from 0 to index -1 so we can provide random questions to the user
        int randomNumber = rand() % index;
        // We will go to the random question in the linked list
        while (randomNumber != 0) {
            randomNumber--;
            current = current->next;
        }
        // If the current question has already been used, it will decrease i and find another question
        if (current->data.used == true) {
            i--;
        }
        // If the current question hasn't been used yet, it will ask the question
        else {
            // SHow the question and the three options
            cout << "Question " << (i + 1) << ": " << "Choose the description that best describe the command shown: \n\t" << current->data.question << "\n" << endl;

            // We will also get the false description randomly from the linked list
            int false1 = rand() % index;
            int false2 = rand() % index;
            // Making sure there will not be any duplication with the correct answer or between the two false answers
            while (false1 == false2 || false1 == randomNumber || false2 == randomNumber) {
                false1 = rand() % index;
                false2 = rand() % index;
            }
            // Finding the two false description from the linked list
            Node<Questions>* currentFalse1 = questionsList.getHead();
            Node<Questions>* currentFalse2 = questionsList.getHead();
            while (false1 != 0) {
                false1--;
                currentFalse1 = currentFalse1->next;
            }
            while (false2 != 0) {
                false2--;
                currentFalse2 = currentFalse2->next;
            }
            // Making sure the options are also randomized
            int randomOptions = rand() % 3;
            if (randomOptions == 0) {
                cout << "\t1. " << current->data.description << "\n" << endl;
                cout << "\t2. " << currentFalse1->data.description << "\n" << endl;
                cout << "\t3. " << currentFalse2->data.description << "\n" << endl;
            }
            else if (randomOptions == 1) {
                cout << "\t1. " << currentFalse1->data.description << "\n" << endl;
                cout << "\t2. " << current->data.description << "\n" << endl;
                cout << "\t3. " << currentFalse2->data.description << "\n" << endl;
            }
            else {
                cout << "\t1. " << currentFalse1->data.description << "\n" << endl;
                cout << "\t2. " << currentFalse2->data.description << "\n" << endl;
                cout << "\t3. " << current->data.description << "\n" << endl;
            }
            // Asking the user for their answer
            int answer;
            do {
                cout << "Enter your answer (1, 2, or 3): ";
                cin >> answer;
                // If the user inputted other than 1,2, or 3 we will ask them to re-enter
                if (answer < 1 || answer > 3) {
                    cout << "Invalid input. Please re-enter 1, 2, or 3.\n" << endl;
                }
            } while (answer < 1 || answer > 3);
            // Check if the answer is correct, if correct add the points to the total points
            if (answer == randomOptions + 1) {
                cout << "Correct: +" << current->data.points << " points.\n" << endl;
                point += current->data.points;
            }
            // If wrong, they get 0 points
            else {
                cout << "Incorrect! Answer was " << randomOptions + 1 << ": +0 points\n" << endl;
            }
            // Mark the current question as used
            current->data.used = true;
        }
    }
    // Return the total points the player received
    return point;
}

// This function will allow the user to add a new command to the list. First the user needs to insert the command,
// then they will add description about the command and the point amount for getting it correct. If the 
// user insert a command that already exists, it will not allow the user to add that command to the list.
void Commands::addCommand() {
    cout << "\n_____________________________ADD COMMAND______________________________\n" << endl;
    cout << "Enter the command you want to add:\n" << endl;
    string userCommand;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    getline(cin, userCommand); // Allow multi-word commands
    //check if this is a duplicate
    Node<Questions>* current = questionsList.getHead();
    bool duplicate = false;
    while (current != nullptr) {
        if (current->data.question == userCommand) {
            duplicate = true;
            break;
        }
        current = current->next;
    }
    if (duplicate) {
        cout << "This command already exits in the list. There can't be a duplicate.\n" << endl;
        return;
    }

    // Ask the user for the description for this command
    string userDescription;
    cout << "Enter the description for the command:\n" << endl;
    getline(cin, userDescription);

    // Ask the user for the point for this command
    cout << "Enter the points for the command (1-3):\n" << endl;
    int userPoints;
    while (true) {
        cin >> userPoints;
        if (cin.fail() || userPoints < 1 || userPoints > 3) {
            cout << "Invalid input. Please re-enter a point between 1-3:\n" << endl;
            cin.clear();
            // To ignore the invalid input that the user entered
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else {
            break;
        }
    }
    // Creating a new command
    Questions q = { userCommand, userDescription, userPoints, false };
    // Adding this command to the linked list
    questionsList.insert(q);
    cout << "Command was added successfully:\n\tNew command:" << userCommand << ",\"" << userDescription << "\"," << userPoints << endl;
}

// This function will display all the commands from the list. It will display the command, description, and the points.
void Commands::displayAllCommands() {
    cout << "\n_________________________DISPLAY ALL COMMANDS_________________________\n" << endl;
    int index = 0;
    //We are looking how many questions are in the linked list
    Node<Questions>* current = questionsList.getHead();
    while (current != nullptr) {
        current = current->next;
        index++;
    }
    current = questionsList.getHead();
    for (int i = 0; i < index; i++) {
        if (current == nullptr) {
            break;
        }
        else {
            cout << "\t" << i + 1 << ". " << current->data.question << ",\"" << current->data.description << "\"," << current->data.points << endl;
            current = current->next;
        }
    }
}

// This function will remove the command that the user choose from the list. At first the function will display all
// the command from the list so user can understand what commands exists. Then, the user will type the command name.
// If that command exists, it will be removed. If it doesn't exists, it will return to menu.
void Commands::removeCommand(){
    cout << "\n_____________________________REMOVE COMMAND______________________________\n" << endl;
    Node<Questions>* current = questionsList.getHead();
    if(current == nullptr){
        cout << "The list is empty. There is nothing to remove.\n" << endl;
        return;
    }
    cout<< "This is the list of Commands currently in the list:\n" << endl;
    displayAllCommands();
    cout << "Enter the command you want to remove:\n" << endl;
    string remove;
    cin >> remove;
    bool exists = false;
    Node<Questions>* prev = nullptr;
    current = questionsList.getHead();

    while (current != nullptr) {
        if (current->data.question == remove) {
            if(prev == nullptr){
                // This means we are removing the head
                questionsList.setHead(current->next);
            } else {
                // In this case we are removing a node that is not the head
                prev->next = current->next;
            }
            delete current;
            cout << "This command exists in the list. \nRemoving from the list\n" << endl;
            exists = true;
            break;
        }
        prev = current;
        current = current->next;
    }
    if(exists == false){
        cout << "This command does not exist in the list.\n" << endl;
    }
}

// Save the command list back to the commands.csv file.
void Commands::save(){
    ofstream file("Commands.csv");
    Node<Questions>* current = questionsList.getHead();
    while (current != nullptr) {
        file << current->data.question << ",\"" << current->data.description << "\"," << current->data.points << "\n";
        current = current->next;
    }
    file.close();
}