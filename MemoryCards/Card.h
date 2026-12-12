#pragma once
#include "Displayable.h"
#include "Matchable.h"
class Card : public Displayable, public Matchable
{

public:
	Card();
	void reveal();
	void hide();
	void Match();
	bool revealed;
	bool matched;
	virtual ~Card();


};

