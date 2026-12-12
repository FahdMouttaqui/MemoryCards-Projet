#pragma once
#include<iostream>
#include<string>
using namespace std;
class Player
{
public :
	string name;
	int score;
	Player(string);                                                                                                                  
	void addPoint(int);
	void display();
	~Player();
};

