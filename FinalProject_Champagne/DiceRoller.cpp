#include "DiceRoller.h"
#include <cstdlib>
#include <ctime>

void DiceRoller::rollAllDice(int dice[], int size) {

	std::srand(static_cast<unsigned int>(std::time(nullptr))); // Seed random number generator with current time to avoid sequence of same numbers
	for (int i = 0; i < size; ++i) {
		// Roll all dice
		dice[i] = std::rand() % 6 + 1; // ROll each die and store values in array
	}
}

void DiceRoller::rollRemainingDice(int dice[], bool selected[], int size) {

	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	for (int i = 0; i < size; ++i) {
		// Roll remaining dice not set aside
		if (!selected[i]) {
			
			dice[i] = std::rand() % 6 + 1; // Roll each die that was not set aside and store values in array
		}
	}
}