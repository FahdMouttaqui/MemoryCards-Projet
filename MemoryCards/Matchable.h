#pragma once
class Matchable
{
public:
	virtual bool isEqual(const Matchable& other) const = 0;
	virtual ~Matchable();
};

