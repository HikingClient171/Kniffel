#pragma once
#include <vector>
#include <string>

int start();
int wuerfel();
std::string ReplacePlaceholder(const std::string& text, const std::string& placeholder, int value);

struct MenuItems
{
    std::string label;
    int ID;
};

struct PlayerData
{
    std::vector<int> values;
};

struct Player
{
    int PlayerID;
    int PlayerPoints;
};

void InitPlayers(int playerCount, int categoryCount);
void GameInit(int currentPlayer, std::vector<PlayerData>& players);
int endGame(int currentPlayer, std::vector<PlayerData>& players);

int calcBigStreet(int Wuerfel[5]);
int calcStreet(int Wuerfel[5]);
int calcFullHouse(int Wuerfel[5]);
int calcDreier(int Wuerfel[5]);
int calcVierer(int Wuerfel[5]);
int calcKniffel(int Wuerfel[5]);

extern std::vector<PlayerData> players;
extern int EndState;
