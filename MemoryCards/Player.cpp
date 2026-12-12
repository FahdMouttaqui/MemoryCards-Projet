#include "Player.h"

Player::Player(string n)
{
	this->name = n;
	this->score = 0;
}

void Player::addPoint(int p) {
	this->score += p;
}

void Player::display() {
	cout << this->name << endl;
	cout << this->score << " Points" << endl;
}

Player::~Player() {

}