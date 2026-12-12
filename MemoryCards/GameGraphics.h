
#pragma once

#include <SFML/Graphics.hpp>
#include "Game.h"

class GameGraphics
{
public:
    sf::RenderWindow window;
    sf::Font font;

    Game* game;

    int firstCard;
    int secondCard;

    bool waiting;
    bool gameOver;
    bool fontLoaded;

    sf::Clock mismatchClock;

    std::string message;

    GameGraphics(int mode);
    ~GameGraphics();

    void run();
    void handleClick(int x, int y);
    void update();
    void draw();

    void drawText(std::string str, float x, float y,
        unsigned int size, sf::Color color);

    void drawCard(int index, float x, float y);
};
