#ifndef TRACKSCORES_H
#define TRACKSCORES_H

#include <string>

class TrackScores {

public:

	void addPlayer(std::string* players, int index, const std::string name, int* scores); // Declare function to add players, player names become constant
	void updateScore(int* scores, int index, int turnScore); // Declare function to update score, player names and array remain constant after initial entry
	void displayScores(std::string* players, int numPlayers, int* scores) const; // Declare function to display current scores, scores are constant when simply being displayed
};

#endif