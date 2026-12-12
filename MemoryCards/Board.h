#pragma once
#include"Card.h"
#include<iostream>
#include<string>
using namespace std;
class Board
{
private:
	int rows;
	int cols;
	
	
public:
	Board(int r, int c);
	int capacity;
	int nbCards;
	~Board();
	void addCard(Card *c);
	void shuffle();
	void display();
	void revealCard(int i);
	void hideCard(int i);
	Card** cards;
	
};

