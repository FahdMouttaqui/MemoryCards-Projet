#include "Card.h"

Card::Card()
{
	this->revealed = false;
	this->matched = false;
}

void Card::reveal()
{
	this->revealed = true;
}

void Card::hide()
{
	this->revealed = false;
}

void Card::Match() {
	this->matched = true;
}

Card::~Card() {

}