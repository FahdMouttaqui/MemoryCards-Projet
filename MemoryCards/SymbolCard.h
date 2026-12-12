#pragma once
#include "Card.h"
#include <iostream>
#include <string>
using namespace std;


class SymbolCard :
    public Card
{
public:
    
    SymbolCard(string);
    string symbol;
    void display() const override;
    bool isEqual(const Matchable& other)const override;
    ~SymbolCard();
};

