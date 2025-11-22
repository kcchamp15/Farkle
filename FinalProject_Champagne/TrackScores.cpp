#include "TrackScores.h"
#include <iostream>

void TrackScores::addPlayer(std::string* players, int index, const std::string name, int* scores) {

		players[index] = name; // Add player names to array
		scores[index] = 0; // Initialize player scores in their respective positions in the array
		std::cout << name << " has been added to the game." << std::endl;
}

void TrackScores::updateScore(int* scores, int index, int turnScore) {

	scores[index] += turnScore;
}

void TrackScores::displayScores(std::string* players, int numPlayers, int* scores) const {

	std::cout << "Current Scores:" << std::endl;

	for (int i = 0; i < numPlayers; ++i) {

		std::cout << players[i] << ": " << scores[i] << std::endl; // Display current scores for all players
	}
}