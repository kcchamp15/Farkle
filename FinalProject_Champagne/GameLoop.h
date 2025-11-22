#ifndef GAMELOOP_H
#define GAMELOOP_H

#include "PlayerChoices.h"
#include "TrackScores.h"
#include "DiceRoller.h"
#include <string>

class Game {

private:

	int numPlayers;
	std::string* players;
	int* scores;
	int currentRound;
	int currentPlayerIndex;
	int turnScore;
	TrackScores tracker;
	int dice[6];
	bool selected[6];
	int winningScore;
	int winningPlayerIndex;
	bool finalRound;
	bool isFarkle();

	int Welcome();
	void displayRules();
	void playerChoices() const;
	void getPlayerInput(std::string& playerInput) const;
	PlayerOptions EvaluateInput(std::string& playerInput);
	std::string getCurrentLeader() const;
	void resetGame();
	void handleSelectDice();
	void handleRollAllDice();
	void handleRollRemainingDice();
	void endTurn();
	int calculateScore() const;
	

public:

	Game();
	~Game();
	void runGame();
};

#endif