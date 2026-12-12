
#include "GameGraphics.h"

#include "NumberCard.h"
#include "CharacterCard.h"
#include "SymbolCard.h"

#include <iostream>
#include <string>

using namespace std;

GameGraphics::GameGraphics(int mode)
    : window(sf::VideoMode({900u, 750u}), "Memory Cards")
{
    game = new Game(4, 4, mode);

    firstCard = -1;
    secondCard = -1;

    waiting = false;
    gameOver = false;

    message = "Find matching pairs!";

    fontLoaded = font.openFromFile(
        "C:/Windows/Fonts/arial.ttf"
    );

    // Initialize players without console input.
    game->players[0] = new Player("Player 1");

    if (mode == 2)
        game->players[1] = new Player("Player 2");

    // Create and shuffle cards.
    game->initializeBoard();
}

GameGraphics::~GameGraphics()
{
    delete game;
}

void GameGraphics::drawText(
    string str,
    float x,
    float y,
    unsigned int size,
    sf::Color color)
{
    if (!fontLoaded)
        return;

    sf::Text text(font, str, size);

    text.setPosition({ x, y });
    text.setFillColor(color);

    window.draw(text);
}

void GameGraphics::drawCard(int index, float x, float y)
{
    float width = 155.f;
    float height = 105.f;

    sf::RectangleShape shape({ width, height });

    shape.setPosition({ x, y });

    Card* c = game->board->cards[index];

    if (c->matched)
    {
        shape.setFillColor(sf::Color(45, 130, 95));
        shape.setOutlineColor(sf::Color(90, 220, 150));
    }
    else if (c->revealed)
    {
        shape.setFillColor(sf::Color(65, 75, 115));
        shape.setOutlineColor(sf::Color(140, 150, 210));
    }
    else
    {
        shape.setFillColor(sf::Color(45, 55, 85));
        shape.setOutlineColor(sf::Color(100, 120, 180));
    }

    shape.setOutlineThickness(3.f);

    window.draw(shape);

    if (c->revealed || c->matched)
    {
        string value = "";
        sf::Color textColor = sf::Color::White;

        if (dynamic_cast<NumberCard*>(c) != nullptr)
        {
            NumberCard* n = dynamic_cast<NumberCard*>(c);

            value = to_string(n->number);
            textColor = sf::Color(255, 210, 100);
        }
        else if (dynamic_cast<CharacterCard*>(c) != nullptr)
        {
            CharacterCard* ch = dynamic_cast<CharacterCard*>(c);

            value = ch->name;
            textColor = sf::Color(150, 210, 255);
        }
        else if (dynamic_cast<SymbolCard*>(c) != nullptr)
        {
            SymbolCard* s = dynamic_cast<SymbolCard*>(c);

            value = s->symbol;
            textColor = sf::Color(255, 170, 210);
        }

        drawText(value, x + 20.f, y + 35.f, 25, textColor);
    }
    else
    {
        drawText("?", x + 65.f, y + 30.f, 35,
                 sf::Color::White);
    }
}

void GameGraphics::handleClick(int x, int y)
{
    if (waiting || gameOver)
        return;

    float startX = 107.f;
    float startY = 195.f;

    float width = 155.f;
    float height = 105.f;
    float gap = 15.f;

    for (int i = 0; i < game->board->nbCards; i++)
    {
        int row = i / 4;
        int col = i % 4;

        float cardX = startX + col * (width + gap);
        float cardY = startY + row * (height + gap);

        if (x >= cardX && x <= cardX + width &&
            y >= cardY && y <= cardY + height)
        {
            Card* c = game->board->cards[i];

            if (c->matched || c->revealed)
                return;

            if (firstCard == -1)
            {
                firstCard = i;
                c->reveal();

                message = "Choose another card!";
            }
            else if (secondCard == -1)
            {
                secondCard = i;
                c->reveal();

                if (game->board->cards[firstCard]->isEqual(*c))
                {
                    game->board->cards[firstCard]->matched = true;
                    c->matched = true;

                    int points = game->calculatePoints(c);

                    game->players[game->currentPlayer]->addPoint(points);

                    game->foundPairs++;

                    message = "MATCH! +" + to_string(points) + " points!";

                    firstCard = -1;
                    secondCard = -1;

                    if (game->foundPairs == game->totalPairs)
                        gameOver = true;
                }
                else
                {
                    message = "No match! Memorize the cards!";
                    waiting = true;
                    mismatchClock.restart();
                }
            }

            return;
        }
    }
}

void GameGraphics::update()
{
    if (waiting &&
        mismatchClock.getElapsedTime().asSeconds() >= 1.2f)
    {
        game->board->hideCard(firstCard);
        game->board->hideCard(secondCard);

        firstCard = -1;
        secondCard = -1;

        waiting = false;

        game->changeTurn();

        message = "Your turn, " +
            game->players[game->currentPlayer]->name + "!";
    }
}

void GameGraphics::draw()
{
    window.clear(sf::Color(20, 25, 42));

    // Title
    drawText("MEMORY CARDS", 320.f, 25.f, 35,
             sf::Color(220, 225, 255));

    // Player information
    drawText(
        game->players[0]->name + " : " +
        to_string(game->players[0]->score) + " pts",
        100.f, 100.f, 22, sf::Color(100, 200, 255)
    );

    if (game->nbPlayers == 2)
    {
        drawText(
            game->players[1]->name + " : " +
            to_string(game->players[1]->score) + " pts",
            600.f, 100.f, 22, sf::Color(255, 180, 120)
        );
    }

    // Current player
    drawText(
        "Turn: " + game->players[game->currentPlayer]->name,
        350.f, 140.f, 20, sf::Color::White
    );

    // Board
    for (int i = 0; i < game->board->nbCards; i++)
    {
        int row = i / 4;
        int col = i % 4;

        float x = 107.f + col * 170.f;
        float y = 195.f + row * 120.f;

        drawCard(i, x, y);
    }

    // Message
    drawText(message, 250.f, 710.f, 20,
             sf::Color(220, 220, 240));

    // Game over
    if (gameOver)
    {
        window.draw(sf::RectangleShape({ 900.f, 750.f }));

        drawText("GAME OVER!", 350.f, 280.f, 40,
                 sf::Color::White);

        if (game->nbPlayers == 2)
        {
            string result;

            if (game->players[0]->score >
                game->players[1]->score)
                result = game->players[0]->name + " WINS!";

            else if (game->players[1]->score >
                     game->players[0]->score)
                result = game->players[1]->name + " WINS!";

            else
                result = "DRAW!";

            drawText(result, 350.f, 350.f, 30,
                     sf::Color(255, 210, 100));
        }
        else
        {
            drawText("Congratulations!", 350.f, 350.f, 30,
                     sf::Color(255, 210, 100));
        }

        drawText("Close the window to exit.",
                 300.f, 430.f, 20, sf::Color::White);
    }

    window.display();
}

void GameGraphics::run()
{
    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (auto mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    handleClick(
                        mouse->position.x,
                        mouse->position.y
                    );
                }
            }
        }

        update();
        draw();
    }
}
