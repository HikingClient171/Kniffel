#include <iostream>
#include <Windows.h>
#include <thread>
#include <chrono>
#include <algorithm>
#include <conio.h>
#include "func.h"


int main()
{
    int startResult;
    int iPlayerNumber;

    system("cls || clear");
    startResult = start();

    if (startResult == 1)
        return 0;

    if (startResult == 3)
    {
        std::cout << "Error quit application\n";
        std::this_thread::sleep_for(std::chrono::seconds(3));
        system("cls || clear");
        return 1;
    }

PlayerNumber:
    system("cls || clear");
    std::cout << "Wie viele Spieler?\n";
    std::cin >> iPlayerNumber;

    if (iPlayerNumber < 1)
    {
        system("cls || clear");
        std::cout << "Falsche Spielerzahl\nEnter zum erneuten Eingeben\n";

        iPlayerNumber = 0;
        _getch();
        goto PlayerNumber;
    }
    if (iPlayerNumber > 100000)
    {
        system("cls || clear");
        std::cout << "Es kann keine Spielerzahl groesser als 100000 sein\nSpielerzahl auf 100000 gesetzt\nEnter zum erneuten Eingeben\n";
        
        iPlayerNumber = 0;
        _getch();
        goto PlayerNumber;
    }
    system("cls || clear");
    std::cout << "Menu steuerung: [w/s]\nAuswahl/Weiter: [Enter]\n\nZum starten Enter druecken\n";
    _getch();

   InitPlayers(iPlayerNumber, 21);

    for (int round = 0; round < 13; round++)
    {
        for (int iPlayer = 0; iPlayer < iPlayerNumber; iPlayer++)
        {
            GameInit(iPlayer, players);
        }
    }
    system("cls || clear");

    std::vector<int> Oben(iPlayerNumber), Unten(iPlayerNumber);
    std::vector<Player> Gesamt;

    for (int iPlayer = 0; iPlayer < iPlayerNumber; iPlayer++)
    {
        Gesamt.push_back({ iPlayer, 0 });

        if (EndState == 0)
            Oben[iPlayer] = endGame(iPlayer, players);

        if (EndState == 1)
            Unten[iPlayer] = endGame(iPlayer, players);

        if (Oben[iPlayer] > 62)
            Oben[iPlayer] += 35;

        Gesamt[iPlayer].PlayerPoints = Oben[iPlayer] + Unten[iPlayer];
    }

    // Sortieren nach Punkten (absteigend)
    std::sort(Gesamt.begin(), Gesamt.end(),
        [](const Player& a, const Player& b)
        {
            return a.PlayerPoints > b.PlayerPoints;
        });

    std::cout << "Platzierungen: [Absteigend]\n";
    for (std::size_t Gewinnausgabe = 0; Gewinnausgabe < Gesamt.size(); Gewinnausgabe++)
    {
        std::cout << "Spieler " << Gesamt[Gewinnausgabe].PlayerID + 1
                  << "\nPunkte: " << Gesamt[Gewinnausgabe].PlayerPoints
                  << "\nPlatzierung: " << Gewinnausgabe + 1
                  << "\n";
    }
    
    std::cout << "Zum Beenden Taste druecken\n";
    _getch();
    return 0;
}
