#include <iostream>
#include "func.h"

int start()
{
	char cUserStart;

	std::cout << "===Kniffel===\nSoll Kniffel gestartet werden? [y/n]\n";
	std::cin >> cUserStart;
	system("cls || clear");

	switch (cUserStart)
	{
	case'Y':
	case'y':
	case'j':
	case'J':
		return 0;

	case'n':
	case'N':
		std::cout << "Exit Kniffel\n";
		return 1;
	}

	return 3;
}

int endGame(int currentPlayer, std::vector<PlayerData>& players)
{
	if (EndState == 0)
	{
		int Oben;

		Oben = players[currentPlayer].values[1]
			+ players[currentPlayer].values[2]
			+ players[currentPlayer].values[3]
			+ players[currentPlayer].values[4]
			+ players[currentPlayer].values[5]
			+ players[currentPlayer].values[6];
		EndState++;
		return Oben;
	}
	else
	{
		int Unten;
		Unten = players[currentPlayer].values[8]
			+ players[currentPlayer].values[9]
			+ players[currentPlayer].values[10]
			+ players[currentPlayer].values[11]
			+ players[currentPlayer].values[12]
			+ players[currentPlayer].values[13]
			+ players[currentPlayer].values[14];
		EndState = 0;
		return Unten;
	}
}