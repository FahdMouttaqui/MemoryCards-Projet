#include "Board.h"

#include<ctime>
Board::Board(int r, int c)
{
	this->rows = r;
	this->cols = c;
	this->nbCards = 0;
	this->capacity = c * r;
	this->cards = new Card * [this->capacity];
	for (int i = 0;i < capacity;i++) {
		cards[i] = nullptr;
	}
	srand(time(0));
}

void Board::addCard(Card* c)
{
	if (nbCards >= capacity) {
		cout << "Board is full!" << endl;
		return;
	}
	this->cards[nbCards++] = c;
}

void Board::shuffle()
{
	for (int i = 0; i < nbCards; i++)
	{
		int j = rand() % nbCards;

		Card* temp = cards[i];
		cards[i] = cards[j];
		cards[j] = temp;
	}
}

void Board::display()
{
	for (int i = 0; i < nbCards; i++)
	{
		if (cards[i] != nullptr)
		{
			if (cards[i]->revealed || cards[i]->revealed)
				cards[i]->display();
			else
				cout << "[ ? ]";
		}
		else
		{
			cout << "[ ? ]";
		}

		cout << "\t";

		if ((i + 1) % cols == 0)
			cout << endl;
	}
}

void Board::revealCard(int i) {
	if (i < 0 || i >= nbCards || cards[i] == nullptr) {
		cout << "invalid index" << endl;
		return;
	}
    this->cards[i]->reveal();
	
}

void Board::hideCard(int i) {
	if (i < 0 || i >= nbCards || cards[i] == nullptr) {
		cout << "invalid index" << endl;
		return;
	}
	if (!(this->cards[i])->matched)
		this->cards[i]->hide();
}

Board::~Board() {
	for (int i = 0;i < this->nbCards;i++) {
		delete cards[i];
		cards[i] = nullptr;
	}
	delete[] cards;
}


