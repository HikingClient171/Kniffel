#include <iostream>
#include <vector>
#include <limits>
#include <conio.h>
#include <time.h>
#include <string>
#include <thread>
#include <chrono>
#include "func.h"

void InitPlayers(int playerCount, int categoryCount)
{
    players.resize(playerCount);

    for (int p = 0; p < playerCount; p++)
    {
        players[p].values.resize(categoryCount, -1);
    }
}

using namespace std;

void GameInit(int currentPlayer, std::vector<PlayerData>& players)
{
    std::vector<MenuItems> menu =
    {
        {"Neu Werfen {value} von 3", -1},
        {"1er = {value}", 1},
        {"2er = {value}", 2},
        {"3er = {value}", 3},
        {"4er = {value}", 4},
        {"5er = {value}", 5},
        {"6er = {value}", 6},
        {"", 0},
        {"Dreierpasch          = {value}", 30},
        {"Viererpasch          = {value}", 40},
        {"Full House     (25P) = {value}", 32},
        {"Kleine Strasse (30P) = {value}", 54},
        {"Grosse Strasse (40P) = {value}", 55},
        {"Kniffel        (50P) = {value}", 50},
        {"Chance               = {value}", 10},
        {"", 0},
        {"{value}", 101}, {"{value}", 102}, {"{value}", 103}, {"{value}", 104}, {"{value}", 105}
    };

    int selected = 0;
    bool running = true;
    char key;
    bool Enter = true;

    int i;
    int W1 = 0, W2 = 0, W3 = 0, W4 = 0, W5 = 0;
    int Wuerfel[5], rerollCount = 0;
    
    for (int wCount = 0; wCount < 5; wCount++)
    {
        Wuerfel[wCount] = wuerfel();
    }
    players[currentPlayer].values[0] = 0;

    while (running)
    {
        system("cls");

        std::cout << "Player: " << currentPlayer + 1 << "\n\n";

        for (i = 0; i < menu.size(); i++)
        {
            if (menu[i].ID == 101)
            {
                std::string line;

                for (int w = 0; w < 5; w++)
                {
                    int idx = i + w; 
                    int value = Wuerfel[w];

                    std::string part = ReplacePlaceholder(menu[idx].label, "{value}" , value);

                    int boxState;

                    if (w == 0)
                        boxState = W1;
                    else if (w == 1)
                        boxState = W2;
                    else if (w == 2)
                        boxState = W3;
                    else if (w == 3)
                        boxState = W4;
                    else if (w == 4)
                        boxState = W5;

                    std::string box = (boxState == 1) ? "[X] " : "[ ] ";
                    part = box + part;

                    if (selected == idx)
                        line += "> " + part + "   ";
                    else
                        line += "  " + part + "   ";
                }
                
                std::cout << line << "\n";

                i += 4;
                continue;
            }

            int value;

            if (menu[i].ID == -1)
            {
                value = rerollCount;
            }
            else
            {
                value = players[currentPlayer].values[i];
            }

            std::string label = ReplacePlaceholder(menu[i].label, "{value}", value);

            if (i == selected)
                std::cout << "> " << label << "\n";
            else
                std::cout << "  " << label << "\n";
        }
        
        key = _getch();

        if (key == 'w' || key == 'W')
        {
            do {
                selected--;
                if (selected < 0)
                    selected = menu.size() - 1;
            } while (menu[selected].ID == 0);
        }
        else if (key == 's' || key == 'S')
        {
            do {
                selected++;
                if (selected >= menu.size())
                    selected = 0;
            } while (menu[selected].ID == 0);
        }
        else if (key == '\r')
        {
            if (Enter)
            {
                if (players[currentPlayer].values[selected] < 0 || menu[selected].ID == -1)
                {
                    MenuItems item = menu[selected];
                    int WuerfelCounter = 0;

                    switch (item.ID)
                    {
                    case 101:
                        if (W1 == 0)
                            W1 = 1;
                        else
                            W1 = 0;
                        break;
                    case 102:
                        if (W2 == 0)
                            W2 = 1;
                        else
                            W2 = 0;
                        break;
                    case 103:
                        if (W3 == 0)
                            W3 = 1;
                        else
                            W3 = 0;
                        break;
                    case 104:
                        if (W4 == 0)
                            W4 = 1;
                        else
                            W4 = 0;
                        break;
                    case 105:
                        if (W5 == 0)
                            W5 = 1;
                        else
                            W5 = 0;
                        break;

                    case -1:
                        if (rerollCount == 3)
                            break;
                        if (W1 == 0)
                            Wuerfel[0] = wuerfel();
                        if (W2 == 0)
                            Wuerfel[1] = wuerfel();
                        if (W3 == 0)
                            Wuerfel[2] = wuerfel();
                        if (W4 == 0)
                            Wuerfel[3] = wuerfel();
                        if (W5 == 0)
                            Wuerfel[4] = wuerfel();
                        rerollCount += 1;
                        break;
                    case 1:
                        players[currentPlayer].values[selected] = 0;
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            if (Wuerfel[WuerfelCounter] == 1)
                                players[currentPlayer].values[selected] += 1;
                        }
                        break;
                    case 2:
                        players[currentPlayer].values[selected] = 0;
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            if (Wuerfel[WuerfelCounter] == 2)
                                players[currentPlayer].values[selected] += 2;
                        }
                        break;
                    case 3:
                        players[currentPlayer].values[selected] = 0;
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            if (Wuerfel[WuerfelCounter] == 3)
                                players[currentPlayer].values[selected] += 3;
                        }
                        break;
                    case 4:
                        players[currentPlayer].values[selected] = 0;
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            if (Wuerfel[WuerfelCounter] == 4)
                                players[currentPlayer].values[selected] += 4;
                        }
                        break;
                    case 5:
                        players[currentPlayer].values[selected] = 0;
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            if (Wuerfel[WuerfelCounter] == 5)
                                players[currentPlayer].values[selected] += 5;
                        }
                        break;
                    case 6:
                        players[currentPlayer].values[selected] = 0;
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            if (Wuerfel[WuerfelCounter] == 6)
                                players[currentPlayer].values[selected] += 6;
                        }
                        break;

                    case 30:
                        players[currentPlayer].values[selected] = calcDreier(Wuerfel);
                        break;
                    case 40:
                        players[currentPlayer].values[selected] = calcVierer(Wuerfel);
                        break;
                    case 32:
                        players[currentPlayer].values[selected] = calcFullHouse(Wuerfel);
                        break;
                    case 54:
                        players[currentPlayer].values[selected] = calcStreet(Wuerfel);
                        break;
                    case 55:
                        players[currentPlayer].values[selected] = calcBigStreet(Wuerfel);
                        break;
                    case 50:
                        players[currentPlayer].values[selected] = calcKniffel(Wuerfel);
                        break;
                    case 10:
                        for (; WuerfelCounter < 5; WuerfelCounter++)
                        {
                            players[currentPlayer].values[selected] += Wuerfel[WuerfelCounter];
                        }
                        break;
                    }
                    if (menu[selected].ID != -1 && menu[selected].ID <= 100)
                        Enter = false;
                }
            }
            else
                running = false;
        }
    }
    return;
}
