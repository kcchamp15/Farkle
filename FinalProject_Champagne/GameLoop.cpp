#include "GameLoop.h"
#include "TrackScores.h"
#include <iostream>
#include <algorithm>
#include <cstring>
#include <fstream>

using namespace std;

Game::Game() : numPlayers(0), players(nullptr), scores(nullptr), currentRound(1), currentPlayerIndex(0), turnScore(0), winningScore(10000), winningPlayerIndex(-1), finalRound(false) {
	// Initialize game
	memset(dice, 0, sizeof(dice));
	memset(selected, 0, sizeof(selected));
}

Game::~Game() {
	// Reset game players and scores
	resetGame();
}

int Game::Welcome() {

	displayRules(); // Reads rules text file

	do {
		// Throwing exception when entering less than 2 players. Added do/while loop to handle input errors and continue asking for valid number of players 
		// Still causes errors when decimal values are inputted. **Flagging this because I may or may not get around to fixing it**
		cout << "\nHow many players will be playing?" << endl;
		cin >> numPlayers;

		if (numPlayers == 1) {

			cout << "\nSorry, but Farkle is not a solo experience. Please find at least one person who likes you enough to play with you." << endl;
		}
		else if (numPlayers < 1) {

			cout << "\nAre you even real...? Doesn't matter. You still need at least two people to play Farkle." << endl;
		}
	} while (numPlayers < 2);

	players = new string[numPlayers]; // Adds player names to array
	scores = new int[numPlayers](); // Initializes and adds player scores to array

	for (int i = 0; i < numPlayers; ++i) {
		// Prompt for player names to be added to array
		string name;
		cout << "\nEnter player " << i + 1 << "'s name: ";
		cin >> name;
		tracker.addPlayer(players, i, name, scores);
	}

	return 0;
}

void Game::displayRules() {
	// Function to display rules from text file
	std::ifstream rules_file("FarkleRules.txt");
	std::string textFileLine;

	if (rules_file.is_open()) {

		while (getline(rules_file, textFileLine)) {
			std::cout << textFileLine << std::endl;
		}
		rules_file.close();
	}
	else {
		std::cout << "Unable to open text file." << std::endl;
	}
}

void Game::playerChoices() const {

	cout << "\nRound " << currentRound << "!\n" << endl; 

	string currentLeader = getCurrentLeader(); // Calls function to display current leader
	int leaderScoreIndex = distance(scores, max_element(scores, scores + numPlayers)); // Searches through length of scores array to find highest score value
	int leaderScore = scores[leaderScoreIndex]; // Returns highest score

	cout << currentLeader << " leads with " << leaderScore << " points." << endl; 
	cout << "It is " << players[currentPlayerIndex] << "'s turn.\n" << endl; 
	cout << "Enter a number:" << endl;
	cout << "1. Select Dice" << endl;
	cout << "2. Roll all dice" << endl;
	cout << "3. Roll remaining dice" << endl;
	cout << "4. Display scores" << endl;
	cout << "5. End turn" << endl;
	cout << "6. Restart" << endl;
	cout << "7. Quit" << endl;
}

void Game::getPlayerInput(string& playerInput) const {

	cin >> playerInput;
}

PlayerOptions Game::EvaluateInput(string& playerInput) {

	PlayerOptions chosenOption = PlayerOptions::None;

	if (playerInput.compare("1") == 0) {
		// Select dice to set aside
		handleSelectDice();
		chosenOption = PlayerOptions::Select;
	}
	else if (playerInput.compare("2") == 0) {
		// Roll all dice
		handleRollAllDice();
		chosenOption = PlayerOptions::RollAll;
	}
	else if (playerInput.compare("3") == 0) {
		// Roll remaining dice
		handleRollRemainingDice();
		chosenOption = PlayerOptions::RollRemaining;
	}
	else if (playerInput.compare("4") == 0) {
		// Display scores
		tracker.displayScores(players, numPlayers, scores);
		chosenOption = PlayerOptions::DisplayScore;
	}
	else if (playerInput.compare("5") == 0) {
		// End turn
		endTurn();
		chosenOption = PlayerOptions::EndTurn;
	}
	else if (playerInput.compare("6") == 0) {
		// Restart game
		cout << "\nGame restarting..." << endl;
		resetGame();
		chosenOption = PlayerOptions::Restart;
	}
	else if (playerInput.compare("7") == 0) {
		// Quit
		cout << "\nThanks for playing!" << endl;
		chosenOption = PlayerOptions::Quit;
	}
	else {

		cout << "\nInvalid input." << endl;
	}
	return chosenOption;
}

string Game::getCurrentLeader() const {

	int maxScoreIndex = distance(scores, max_element(scores, scores + numPlayers)); // Searches through length of player array to find player with highest score
	return players[maxScoreIndex]; // Returns leading player
}

void Game::handleSelectDice() { //**Currently selecting wrong dice from array after user inputs desired dice to set aside. *FIXED*
	// Function for selecting dice to set aside
	bool selecting = true; // Initialize player into "selecting" status
	int remainingDiceIndex[6];
	int remainingCount = 0;

	for (int i = 0; i < 6; ++i) {
		// Keep track of index of remaining dice
		if (!selected[i]) {

			remainingDiceIndex[remainingCount++] = i;
		}
	}

	while (selecting) {
		// Prompt player to enter dice they want to set aside
		int dieNumber;
		cout << "\nEnter the number of a die you would like to set aside (1-6). Enter 0 to stop:" << endl;
		cin >> dieNumber;

		if (dieNumber == 0) {
			// Exit if player enters 0
			selecting = false;
		}
		else if (dieNumber < 1 || dieNumber > remainingCount) {
			// Error if player enters number outside of dice array
			cout << "\nInvalid die number. Please select a die between 1 and 6. Enter 0 to stop:" << endl;
		}
		else {
			// Update selected dice array
			int actualDiceIndex = remainingDiceIndex[dieNumber - 1];
			selected[actualDiceIndex] = true;
		}
	}

	cout << "\nSelected Dice:" << endl;
	for (int i = 0; i < 6; ++i) {
		// Display selected dice
		if (selected[i]) {

			cout << dice[i] << " ";
		}
	}

	cout << "\nRemaining Dice:" << endl;
	for (int i = 0; i < 6; ++i) {
		// Display selected dice
		if (!selected[i]) {

			cout << dice[i] << " ";
		}
	}

	cout << endl;
	turnScore = calculateScore(); // Update turn score
	cout << "Current turn score: " << turnScore << endl;
}

void Game::handleRollAllDice() {
	// Roll all six dice and display values
	DiceRoller::rollAllDice(dice, 6);
	cout << "\nRolled dice:" << endl;
	for (int i = 0; i < 6; ++i) {

		cout << dice[i] << " ";
		selected[i] = false; // Reset selected dice array
	}

	turnScore = calculateScore(); // Update turn score
	cout << "\nCurrent turn score: " << turnScore << endl;

	if (isFarkle()) {

		cout << "FARKLE!. No points rewarded this turn." << endl;
		currentPlayerIndex = (currentPlayerIndex + 1) % numPlayers;
		memset(dice, 0, sizeof(dice));
		memset(selected, 0, sizeof(selected));
		turnScore = 0;
	}
}

void Game::handleRollRemainingDice() {
	// Roll remaining non-selected dice and display values
	DiceRoller::rollRemainingDice(dice, selected, 6);
	cout << "\nRolled remaining dice:" << endl;
	for (int i = 0; i < 6; ++i) {

		if (!selected[i]) {
			// Display values if selected dice array is true
			cout << dice[i] << " ";
		}
	}

	turnScore = calculateScore(); // Update turn score
	cout << "\nCurrent turn score: " << turnScore << endl;

	if (isFarkle()) {

		cout << "FARKLE! No points rewarded this turn." << endl;
		currentPlayerIndex = (currentPlayerIndex + 1) % numPlayers;
		memset(dice, 0, sizeof(dice));
		memset(selected, 0, sizeof(selected));
		turnScore = 0;
	}
}

int Game::calculateScore() const {

	int score = 0;
	int counts[6] = { 0 }; // Initialize counts array

	for (int i = 0; i < 6; ++i) {
		// Count occurrences of each dice value
		if (selected[i]) {

			counts[dice[i] - 1]++;
		}
	}

	for (int i = 0; i < 6; ++i) {
		// Calculate score based on counts
		if (counts[i] >= 3) {
			// Check for three of a kind
			if (i == 0) {

				score += 1000; // Add 1000 if three 1's rolled
			}
			else {

				score += (i + 1) * 100; // Three of any other number is worth 100 times face value
			}

			counts[i] -= 3; // Remove from counts
		}
		
		if (i == 0) {
			// Single 1's
			score += counts[i] * 100;
		}
		else if (i == 4) {
			// Single 5's
			score += counts[i] * 50;
		}
	}

	return score;
}

bool Game::isFarkle() { // *FIXED* Issue where Farkle was not correctly being checked
	// Check for Farkle
	int counts[6] = { 0 }; // Initialize counts array

	for (int i = 0; i < 6; ++i) {

		if (!selected[i]) {
			// Check if any dice are 1 or 5
			if (dice[i] == 1 || dice[i] == 5) {

				return false;
			}

			// Check for three of a kind
			int count = 1;
			for (int j = i + 1; j < 6; ++j) {

				if (!selected[j] && dice[i] == dice[j]) {

					count++;
				}
			}

			if (count >= 3) {

				return false;
			}
		}
	}

	return true;
}

void Game::endTurn() {

	scores[currentPlayerIndex] += turnScore;
	cout << endl << players[currentPlayerIndex] << "'s turn ends with a score of " << turnScore << ". Total Score: " << scores[currentPlayerIndex] << endl;
	turnScore = 0; // Reset turn score for next player
	memset(dice, 0, sizeof(dice)); // Reset dice array for next player
	memset(selected, 0, sizeof(selected)); // Reset selected dice array for next player
	bool newWinner = false;
	string input;
	PlayerOptions chosenOption = PlayerOptions::None;

	if (scores[currentPlayerIndex] >= winningScore) {
		// Check if player has reached 10,000 points
		if (winningPlayerIndex == -1 || scores[currentPlayerIndex] > scores[winningPlayerIndex]) {

			winningPlayerIndex = currentPlayerIndex;
			finalRound = true;
			cout << players[currentPlayerIndex] << " has reached the winning score of " << scores[currentPlayerIndex] << " points!" << endl;
			cout << "But it's not over yet..." << endl;
			cout << "Each player will receive one chance to beat " << players[currentPlayerIndex] << "'s score." << endl;
			cout << "If a player succeeds, they are marked as the new leader, and the final round will reset. Play continues until no new high score is set." << endl;
		}
	}
	currentPlayerIndex = (currentPlayerIndex + 1) % numPlayers; // Move to next player
	
	if (finalRound && currentPlayerIndex == 0) {
		// Check if full round has been completed during final round
		for (int i = 0; i < numPlayers; ++i) {
			// Check if player takes the lead
			if (i != winningPlayerIndex && scores[i] > scores[winningPlayerIndex]) {

				winningPlayerIndex = i;
				newWinner = true;
				cout << players[i] << " has taken the elad with " << scores[i] << " points!" << endl;
				break;
			}
		}

		if (!newWinner) {
			// Display winner and ask to play again
			cout << players[winningPlayerIndex] << " wins the game with " << scores[winningPlayerIndex] << " points!" << endl;
			finalRound = false;
			cout << "\nPlay again? y/n" << endl;
			cin >> input;
			if (input == "y") {
				// Restart
				resetGame();
				chosenOption = PlayerOptions::Restart;
			}
			else if (input == "n") {
				// Quit
				cout << "\nThanks for playing!" << endl;
				chosenOption = PlayerOptions::Quit;
			}
			else {

				cout << "Look, it's a simple question. Do you want to play again or not? y/n" << endl;
				cin >> input;
			}
		}
		else if (!finalRound && currentPlayerIndex == 0) {
			// Advance round
			++currentRound;
		}
	}
}

void Game::resetGame() {
	// Reset all game variables and start from the beginning
	delete[] players;
	delete[] scores;
	numPlayers = 0;
	currentRound = 1;
	currentPlayerIndex = 0;
	turnScore = 0;
	players = nullptr;
	scores = nullptr;
	memset(dice, 0, sizeof(dice));
	memset(selected, 0, sizeof(selected));
	winningScore = 10000;
	winningPlayerIndex = -1;
	finalRound = false;

	Welcome();
	DiceRoller::rollAllDice(dice, 6);
}

void Game::runGame() { // **After restarting game and entering player number and names, the game restarts again. Once number and names entered again, the game plays out as normal *FIXED*
					   // Moved the if-loop for a chosen restart into the do/while loop for any input that is not "quit"
					   // **Game still does not quit when choosing "quit", instead it restarts once more then quits after player names entered
	PlayerOptions chosenOption = PlayerOptions::None;

	do {

		Welcome();
		DiceRoller::rollAllDice(dice, 6); // Initialize dice

		string playerInput;

		if (chosenOption != PlayerOptions::Quit) {
			// Loop through players until restart or quit
			currentPlayerIndex = 0;
			while (chosenOption != PlayerOptions::Quit && chosenOption != PlayerOptions::Restart) {

				do {

					playerChoices();
					getPlayerInput(playerInput);
					chosenOption = EvaluateInput(playerInput);

					if (chosenOption == PlayerOptions::Quit) {

						break;
					}
				} while (chosenOption != PlayerOptions::EndTurn && !isFarkle());

				if (chosenOption == PlayerOptions::EndTurn) {

					endTurn();
				}

				if (chosenOption == PlayerOptions::Restart) {

					resetGame();
				}

				if (chosenOption == PlayerOptions::Quit || chosenOption == PlayerOptions::Restart) {

					break;
				}
			} 
		}
	} while (chosenOption != PlayerOptions::Quit);

	cout << "\nGame Over!";
}