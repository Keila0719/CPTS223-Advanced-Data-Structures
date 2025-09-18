#include "Game.hpp"

// Shows the menu where the user has 7 option. If the user chose something other than the option, it will asks the user
// to re-enter the option.
void Game::displayMenu() {
    int answer;

    leaderboard.loadFromFile();
    command.loadQuestions();
    do {
        //Before anything starts we will load the leaderboard
        cout << "\n_________________________________MENU_________________________________\n" << endl;
        cout << "1. View rules\n2. Play new game\n3. Add command\n4. Remove command\n5. Display all commands\n6. Show leader board\n7. Save and Exit" << endl;
        std::cin >> answer;
        cout << "\n______________________________________________________________________\n" << endl;
        switch (answer) {
        case 1:
            cout << "1. View rules" << endl;
            viewRules();
            break;
        case 2:
            cout << "2. Play new game" << endl;

            newGame();
            break;
        case 3:
            cout << "3. Add command" << endl;
            command.addCommand();
            break; 
        case 4:
            cout << "4. Remove command" << endl;
            command.removeCommand();
            break;
        case 5:
            cout << "5. Display all commands" << endl;
            command.displayAllCommands();
            break;
        case 6:
            cout << "6. Show leader board" << endl;
            leaderboard.displayTopThree();
            break;
        case 7:
            // Exit
            cout << "7. Saving and Exiting the program.\n";
            saveAndExit();
            break;
        default:
            std::cout << "Invalid choice. Please re-enter:\n";
            std::cin >> answer;
        }
    } while (answer != 7);
}

// Option 1: It will display the rule so the user can understand how to play the game.
void Game::viewRules() {
    cout << "\n_________________________________RULE_________________________________\n\n" << endl;
    cout << "1. This game will provide you with 20 questions about Linux commands\n" << endl;
	cout << "2. Each question will have 3 choices with only one of the option to be correct\n" << endl;
	cout << "3. For each correct answer, you will receive 1-3points depending on the difficulty of the question\n" << endl;
    cout << "4. At the end of the game, your total points will be recorded in the leaderboard\n" << endl;
	cout << "5. Top 3 players with the highest points will be displayed in the leaderboard\n" << endl;
	cout << "Enjoy!\n" << endl;
}

// Option 2: It will start a new game where the user is asked to answer 20 questions. At first, they are asked to insert 
//           their name. Each questions has 3 option with 1 Correct and 2 wrong. 
//           Each question they get correct, the user will earn points. At the end their name and points will be in the 
//           player list and top 3 players will be displayed.
void Game::newGame() {
    string name;
    int point;
    cout << "\n_______________________________NEW GAME_______________________________\n" << endl;

    // Ask the user for their name
    cout << "Enter your name:\n" << endl;
    cin >> name;

    // Making sure to reset the game before playing a new game
    command.reset();
    // Randomly select 20 unique commands for the user to answer *NO repeats
    // For each command, show the command name and show the 3 choices 1 correct and 2 incorrect
    point = command.questions();
    if (point != -1) {
        // Show Final Score
        cout << "Your final score is: " << point<< "!\n" << endl;

        // Add the player's data into Leaderboard and insert it in order by their points
        leaderboard.update(name, point);
        cout << "\n______________________________________________________________________\n" << endl;

        // Display the top three players
        leaderboard.displayTopThree(); 
    }
}

// Option 7: It will save the commands linkedlist to Commands.csv and player linkedlist to Leaderboard.csv and exit the game.
void Game::saveAndExit() {
    cout << "\n____________________________SAVE AND EXIT_____________________________\n" << endl;
    command.save();
    leaderboard.save();
    cout << "Data has been saved. Exiting the program.\n" << endl;
    exit(0);
}
