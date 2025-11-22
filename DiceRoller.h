#ifndef DICEROLLER_H
#define DICEROLLER_H

class DiceRoller {

public:

	static void rollAllDice(int dice[], int size);
	static void rollRemainingDice(int dice[], bool selected[], int size);
};

#endif