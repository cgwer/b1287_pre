#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include <ctime>

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update();
    void render();
    
    // Helper to get grid coordinates from mouse position
    sf::Vector2i getGridPos(int mouseX, int mouseY);

    const int DIMENSION = 20;
    const int TILE_SIZE = 40;
    const int TILE_PADDING = 1;
    const int TOP_OFFSET = 55;

    sf::RenderWindow window;
    Board board;
    sf::Font font;
    
    // GUI Resources
    // Instead of raw pointers array, we'll draw on the fly or use a single shape reused
    sf::RectangleShape tileShape;
    sf::Text textObj;
    sf::Text timerText;

    std::clock_t startTime;
    bool isRunning = false; // timer running
    bool stop = false;      // game ended
};
