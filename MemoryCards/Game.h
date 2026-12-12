
#pragma once

#include "Board.h"
#include "Player.h"

class Game
{
public:
    Board* board;
    Player* player;
    int totalPairs;
    int foundPairs;
    Game(int rows, int cols);
    void initializePlayers();
    void initializeBoard();
    void playTurn();
    int calculatePoints(Card* c);
    void start();
    ~Game();
};
