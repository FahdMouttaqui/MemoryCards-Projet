#include "CharacterCard.h"

CharacterCard::CharacterCard(string n)
{
	this->name = n;
}

void CharacterCard::display() const
{
	cout << this->name << endl;
}

bool CharacterCard::isEqual(const Matchable& other) const
{
    const CharacterCard* c = dynamic_cast<const CharacterCard*>(&other);

    if (c == nullptr)
        return false;

    return this->name == c->name;
}

CharacterCard::~CharacterCard() {}






