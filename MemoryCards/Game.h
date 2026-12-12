
#pragma once

#include "Board.h"
#include "Player.h"

class Game
{
public:
    Board* board;
    Player** players;

    int nbPlayers;
    int currentPlayer;
    int totalPairs;
    int foundPairs;
    int mode;

    Game(int rows, int cols, int m);

    void initializePlayers();
    void initializeBoard();

    void playTurn();
    int calculatePoints(Card* c);

    void changeTurn();
    void start();

    ~Game();
};
