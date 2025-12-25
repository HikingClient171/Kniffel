#include <string>
#include <vector>
#include <random>
#include "func.h"

std::string ReplacePlaceholder(const std::string& text, const std::string& placeholder, int value)
{
    std::string result = text;
    size_t pos = result.find(placeholder);

    if (pos != std::string::npos)
    {
        if (value == -1)
        {
            result.replace(pos, placeholder.length(), "");
        }
        else
        {
            result.replace(pos, placeholder.length(), std::to_string(value));
        }
    }

    return result;
}

int wuerfel()
{
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<int> dist(1, 6);

    return dist(gen);
}

int calcBigStreet(int Wuerfel[5])
{
    int CountFünf = 0;
    int Count[6] = { 0 };

    for (int i = 0; i < 5; i++)
    {
        Count[Wuerfel[i] - 1]++;
    }

    for (int i = 0; i < 6; i++)
    {
        if (Count[i] == 1)
            CountFünf++;
    }

    if (CountFünf == 5)
        return 40;
    else
        return 0;
}

int calcStreet(int Wuerfel[5])
{
    int CountVier = 0;
    int Count[6] = { 0 };
    
    for (int i = 0; i < 5; i++)
    {
        Count[Wuerfel[i] - 1]++;
    }

    if (Count[0] > 0 && Count[1] > 0 && Count[2] > 0 && Count[3] > 0)
        return 30;
    else if (Count[1] > 0 && Count[2] > 0 && Count[3] > 0 && Count[4] > 0)
        return 30;
    else if (Count[2] > 0 && Count[3] > 0 && Count[4] > 0 && Count[5] > 0)
        return 30;
    else
        return 0;
}

int calcFullHouse(int Wuerfel[5])
{
    int CountZweier = 0;
    int CountDreier = 0;
    int Count[6] = { 0 };

    for (int i = 0; i < 5; i++)
    {
        Count[Wuerfel[i] - 1]++;
    }

    for (int i = 0; i < 6; i++)
    {
        if (Count[i] == 2)
            CountZweier++;
        else if (Count[i] == 3)
            CountDreier++;
    }

    if (CountZweier == 1 && CountDreier == 1)
        return 25;
    else
        return 0;
}

int calcDreier(int Wuerfel[5])
{
    int CountDrei = 0;
    int Num = 0;
    int Count[6] = { 0 };

    for (int i = 0; i < 5; i++)
    {
        Count[Wuerfel[i] - 1]++;
    }

    for (int i = 0; i < 6; i++)
    {
        if (Count[i] >= 3)
            CountDrei++;
    }

    if (CountDrei == 1)
    {
        int returnWuerfelCount = Count[Num] * 4;
        return returnWuerfelCount;
    }
    else
        return 0;
}

int calcVierer(int Wuerfel[5])
{
    int CountVier = 0;
    int Num = 0;
    int Count[6] = { 0 };

    for (int i = 0; i < 5; i++)
    {
        Count[Wuerfel[i] - 1]++;
    }

    for (int i = 0; i < 6; i++)
    {
        if (Count[i] >= 4)
        {
            Num = i;
            i = 6;
            CountVier++;
        }
    }

    if (CountVier == 1)
    {
        int returnWuerfelCount = Count[Num] * 4;
        return returnWuerfelCount;
    }
    else
    return 0;
}

int calcKniffel(int Wuerfel[5])
{
    int CountKniffel = 0;
    int Num = 0;
    int Count[6] = { 0 };

    for (int i = 0; i < 5; i++)
    {
        Count[Wuerfel[i] - 1]++;
    }

    for (int i = 0; i < 6; i++)
    {
        if (Count[i] == 5)
        {
            Num = i;
            i = 6;
            CountKniffel++;
        }
    }

    if (CountKniffel == 1)
        return 50;
    else
        return 0;
}
