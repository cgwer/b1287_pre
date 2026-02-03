#include "Game.h"
#include <iostream>
#include <string>
#include <optional>

Game::Game() 
    : board(DIMENSION, DIMENSION, ((DIMENSION * DIMENSION) / 4) - 1),
      window(sf::VideoMode({(unsigned int)(41 * DIMENSION - 1), (unsigned int)((41 * DIMENSION - 1) + 55)}), "Minesweeper") 
{
    // Load font
    // Note: Adjusted path assuming running from build directory or similar, 
    // but preserving original relative path logic logic if possible.
    // Original was "../../src/courier-normal.ttf"
    if (!font.openFromFile("../../src/courier-normal.ttf")) {
        // Fallback for different CWD
        if (!font.openFromFile("src/courier-normal.ttf")) {
             if (!font.openFromFile("courier-normal.ttf")) {
                 std::cerr << "Failed to load font!" << std::endl;
             }
        }
    }

    tileShape.setSize(sf::Vector2f((float)TILE_SIZE, (float)TILE_SIZE));
    
    textObj.setFont(font);
    textObj.setCharacterSize(20);
    
    timerText.setFont(font);
    timerText.setCharacterSize(45);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition({0.f, 1.f});
    timerText.setString("0");
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (stop) return;

            sf::Vector2i gridPos = getGridPos(mouseButton->position.x, mouseButton->position.y);
            int x = gridPos.x;
            int y = gridPos.y;

            if (x >= 0 && x < DIMENSION && y >= 0 && y < DIMENSION) {
                // First click handling
                if (!isRunning) {
                    startTime = std::clock();
                    isRunning = true;
                    board.ensureInitialized(x, y);
                }

                if (mouseButton->button == sf::Mouse::Button::Left) {
                    board.reveal(x, y);
                } else if (mouseButton->button == sf::Mouse::Button::Right) {
                    board.toggleFlag(x, y);
                }
            }
        }
    }
}

void Game::update() {
    if (board.isGameOver()) {
        stop = true;
        isRunning = false;
    }
    
    if (isRunning && !stop) {
        double time = ((int)std::clock() - (int)startTime) / CLOCKS_PER_SEC;
        timerText.setString(std::to_string((int)time));
        
        // Centering logic from original
        double windowWidth = 41 * DIMENSION - 1;
        if (time < 10) {
            timerText.setPosition({(float)(windowWidth / 2 - 45), 1.f});
        } else if (time < 100) {
            timerText.setPosition({(float)(windowWidth / 2 - 67), 1.f});
        } else if (time < 1000) {
            timerText.setPosition({(float)(windowWidth / 2 - 90), 1.f});
        } else {
            timerText.setPosition({(float)(windowWidth / 2 - 112), 1.f});
        }
    }
}

void Game::render() {
    window.clear();

    for (int i = 0; i < DIMENSION; i++) {
        for (int j = 0; j < DIMENSION; j++) {
            float x = (float)(41 * i);
            float y = (float)(41 * j + TOP_OFFSET);
            
            tileShape.setPosition({x, y});

            // Determine color and text based on cell state
            if (board.isRevealed(i, j)) {
                if (board.isMine(i, j)) {
                    tileShape.setFillColor(sf::Color::Black); // Exploded mine
                    window.draw(tileShape);
                } else {
                    int neighbors = board.getNeighborMines(i, j);
                    if (neighbors == 0) {
                        tileShape.setFillColor(sf::Color(100, 100, 100));
                    } else {
                        tileShape.setFillColor(sf::Color(200, 200, 200));
                    }
                    window.draw(tileShape);
                    
                    if (neighbors > 0) {
                        textObj.setString(std::to_string(neighbors));
                        textObj.setFillColor(sf::Color::Black);
                        textObj.setPosition({x + 16.0f, y + 8.0f});
                        window.draw(textObj);
                    }
                }
            } else {
                if (board.isFlagged(i, j)) {
                     tileShape.setFillColor(sf::Color(255, 255, 255));
                     window.draw(tileShape);
                     
                     textObj.setString("M");
                     textObj.setFillColor(sf::Color::Black);
                     textObj.setPosition({x + 16.0f, y + 8.0f});
                     window.draw(textObj);
                } else {
                    tileShape.setFillColor(sf::Color(255, 255, 255)); // Hidden
                    window.draw(tileShape);
                }
            }
        }
    }

    window.draw(timerText);
    window.display();
}

sf::Vector2i Game::getGridPos(int mouseX, int mouseY) {
    if (mouseY < TOP_OFFSET) return {-1, -1};
    return {mouseX / 41, (mouseY - TOP_OFFSET) / 41};
}
