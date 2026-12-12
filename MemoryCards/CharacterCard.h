#pragma once
#include "Card.h"
#include <iostream>
#include <string>
using namespace std;
class CharacterCard :
    public Card
{
public:
    string name;
    CharacterCard(string);
    void display() const override;
    bool isEqual(const Matchable& other) const override;
    ~CharacterCard();
};

