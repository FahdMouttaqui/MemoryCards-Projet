#include "SymbolCard.h"

SymbolCard::SymbolCard(string s)
{
	this->symbol = s;
}

void SymbolCard::display() const {
	cout << this->symbol << endl;
}

bool SymbolCard::isEqual(const Matchable& other) const
{
    const SymbolCard* c = dynamic_cast<const SymbolCard*>(&other);

    if (c == nullptr)
        return false;

    return this->symbol == c->symbol;
}

SymbolCard::~SymbolCard() {}
