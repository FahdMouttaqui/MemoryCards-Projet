
#include "Game.h"
#include "NumberCard.h"
#include "CharacterCard.h"
#include "SymbolCard.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

Game::Game(int rows, int cols, int m)
{
    board = new Board(rows, cols);

    mode = m;
    currentPlayer = 0;
    foundPairs = 0;
    totalPairs = (rows * cols) / 2;

    if (mode == 1)
        nbPlayers = 1;
    else
        nbPlayers = 2;

    players = new Player * [nbPlayers];

    for (int i = 0; i < nbPlayers; i++)
        players[i] = nullptr;
}

void Game::initializePlayers()
{
    string name;

    for (int i = 0; i < nbPlayers; i++)
    {
        cout << "Enter name of Player " << i + 1 << ": ";
        cin >> name;

        players[i] = new Player(name);
    }
}

void Game::initializeBoard()
{
    string characters[] = {"Mario", "Luigi", "Sonic", "Link", "Kirby"};

    string symbols[] = {"*", "#", "@", "$", "%"};

    for (int i = 0; i < totalPairs; i++)
    {
        if (i % 3 == 0)
        {
            int value = i / 3 + 1;

            board->addCard(new NumberCard(value));
            board->addCard(new NumberCard(value));
        }
        else if (i % 3 == 1)
        {
            string name = characters[(i / 3) % 5];

            board->addCard(new CharacterCard(name));
            board->addCard(new CharacterCard(name));
        }
        else
        {
            string symbol = symbols[(i / 3) % 5];

            board->addCard(new SymbolCard(symbol));
            board->addCard(new SymbolCard(symbol));
        }
    }

    board->shuffle();
}

int Game::calculatePoints(Card* c)
{
    if (dynamic_cast<NumberCard*>(c) != nullptr)
        return 10;

    if (dynamic_cast<CharacterCard*>(c) != nullptr)
        return 30;

    if (dynamic_cast<SymbolCard*>(c) != nullptr)
        return 50;

    return 0;
}

void Game::changeTurn()
{
    currentPlayer = (currentPlayer + 1) % nbPlayers;
}


void Game::playTurn()
{
    int first, second;

    cout << "\n================================" << endl;
    cout << "Current player: "
        << players[currentPlayer]->name << endl;

    board->display();

    cout << "\nChoose first card (0 to "
        << board->capacity - 1 << "): ";
    cin >> first;

    if (first < 0 || first >= board->nbCards ||
        board->cards[first] == nullptr ||
        board->cards[first]->matched)
    {
        cout << "Invalid selection!" << endl;
        return;
    }

    board->revealCard(first);
    board->display();

    cout << "\nChoose second card: ";
    cin >> second;

    if (second < 0 || second >= board->nbCards ||
        second == first ||
        board->cards[second] == nullptr ||
        board->cards[second]->matched)
    {
        cout << "Invalid selection!" << endl;
        board->hideCard(first);
        return;
    }

    board->revealCard(second);
    board->display();

    if (board->cards[first]->isEqual(*board->cards[second]))
    {
        cout << "\nMATCH FOUND!" << endl;

        board->cards[first]->matched = true;
        board->cards[second]->matched = true;

        int points = calculatePoints(board->cards[first]);

        players[currentPlayer]->addPoint(points);

        cout << players[currentPlayer]->name
            << " earned " << points << " points!" << endl;

        foundPairs++;

        cout << "You get another turn!" << endl;
    }
    else
    {
        cout << "\nNo match!" << endl;
        cout << "Memorize the cards!" << endl;
        cout << "Press ENTER to continue...";

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();

        board->hideCard(first);
        board->hideCard(second);

        changeTurn();
    }
}


void Game::start()
{
    if (board->capacity % 2 != 0 || board->capacity < 2)
    {
        cout << "Invalid board dimensions!" << endl;
        return;
    }

    initializePlayers();
    initializeBoard();

    while (foundPairs < totalPairs)
    {
        playTurn();
    }

    cout << "\n========== GAME OVER ==========" << endl;

    for (int i = 0; i < nbPlayers; i++)
        players[i]->display();

    if (nbPlayers == 2)
    {
        if (players[0]->score > players[1]->score)
            cout << players[0]->name << " WINS!" << endl;

        else if (players[1]->score > players[0]->score)
            cout << players[1]->name << " WINS!" << endl;

        else
            cout << "DRAW!" << endl;
    }
    else
    {
        cout << "Congratulations! You completed the game!" << endl;
    }
}

Game::~Game()
{
    delete board;

    for (int i = 0; i < nbPlayers; i++)
        delete players[i];

    delete[] players;
}
