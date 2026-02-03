#pragma once
#include <vector>
#include <random>
#include "Cell.h"

class Board {
public:
    Board(int width, int height, int numMines);

    // Core actions
    void reveal(int x, int y);
    void toggleFlag(int x, int y);
    
    // State queries
    bool isMine(int x, int y) const;
    bool isRevealed(int x, int y) const;
    bool isFlagged(int x, int y) const;
    int getNeighborMines(int x, int y) const;
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    // Game status
    bool isGameOver() const { return gameOver; }
    bool isGameWon() const;
    void setGameOver(bool state) { gameOver = state; }

    // Initialization (safe start)
    void ensureInitialized(int firstClickX, int firstClickY);

private:
    int width;
    int height;
    int numMines;
    std::vector<std::vector<Cell>> grid;
    bool initialized = false;
    bool gameOver = false;

    void placeMines(int safeX, int safeY);
    void calculateNumbers();
    bool isValid(int x, int y) const;
    void revealAllMines();
};
