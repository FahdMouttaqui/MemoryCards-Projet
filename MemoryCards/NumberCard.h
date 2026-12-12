#pragma once
#include "Card.h"
#include<iostream>
#include<string>
using namespace std;
class NumberCard :
    public Card
{
public:
    int number;
    NumberCard(int);
    void display() const override;
    bool isEqual(const Matchable& other) const override;
    ~NumberCard();
};

