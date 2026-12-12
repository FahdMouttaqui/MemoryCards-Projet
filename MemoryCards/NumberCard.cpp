#include "NumberCard.h"

NumberCard::NumberCard(int n)
{
	this->number = n;
}

void NumberCard::display() const
{
	cout << this->number << endl;
}

bool NumberCard::isEqual(const Matchable& other) const
{
    const NumberCard* n = dynamic_cast<const NumberCard*>(&other);

    if (n == nullptr)
        return false;

    return this->number == n->number;
}

NumberCard::~NumberCard() {

}


