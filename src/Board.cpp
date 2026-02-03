#include "Board.h"
#include <algorithm>

Board::Board(int width, int height, int numMines) 
    : width(width), height(height), numMines(numMines) {
    grid.resize(width, std::vector<Cell>(height));
}

// Check if coordinates are within the board
bool Board::isValid(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

// Places mines randomly, ensuring the first clicked cell is safe (and preferably 0)
// Improved from original inefficient loop
void Board::placeMines(int safeX, int safeY) {
    int minesPlaced = 0;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(0, width - 1);
    std::uniform_int_distribution<> disY(0, height - 1);

    while (minesPlaced < numMines) {
        int x = disX(gen);
        int y = disY(gen);

        // Don't place mine on existing mine or on the safe starting spot
        // Original code tried to ensure start was a '0' (no neighbors). 
        // We will try to respect that by avoiding the 3x3 area around safeX, safeY if possible,
        // or just safeX, safeY. 
        // To strictly match "start on 0" behavior without infinite loops:
        // We avoid the 3x3 area around the first click.
        
        bool isSafeZone = false;
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (x == safeX + dx && y == safeY + dy) {
                    isSafeZone = true;
                }
            }
        }

        if (!grid[x][y].isMine && !isSafeZone) {
            grid[x][y].isMine = true;
            minesPlaced++;
        }
    }
}

void Board::calculateNumbers() {
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            if (grid[x][y].isMine) continue;

            int count = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (isValid(nx, ny) && grid[nx][ny].isMine) {
                        count++;
                    }
                }
            }
            grid[x][y].neighborMines = count;
        }
    }
}

void Board::ensureInitialized(int firstClickX, int firstClickY) {
    if (!initialized) {
        placeMines(firstClickX, firstClickY);
        calculateNumbers();
        initialized = true;
    }
}

void Board::reveal(int x, int y) {
    if (!isValid(x, y) || grid[x][y].isRevealed || grid[x][y].isFlagged || gameOver) {
        return;
    }

    // Initialize board on first real reveal if not done yet
    // (Though normally we call ensureInitialized before this)
    if (!initialized) {
        ensureInitialized(x, y);
    }

    grid[x][y].isRevealed = true;

    if (grid[x][y].isMine) {
        gameOver = true;
        revealAllMines();
        return;
    }

    // Flood fill if it's a '0'
    if (grid[x][y].neighborMines == 0) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                reveal(x + dx, y + dy);
            }
        }
    }
}

void Board::toggleFlag(int x, int y) {
    if (!isValid(x, y) || grid[x][y].isRevealed || gameOver) {
        return;
    }
    grid[x][y].isFlagged = !grid[x][y].isFlagged;
}

void Board::revealAllMines() {
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            if (grid[x][y].isMine) {
                grid[x][y].isRevealed = true;
            }
        }
    }
}

bool Board::isMine(int x, int y) const { return isValid(x, y) ? grid[x][y].isMine : false; }
bool Board::isRevealed(int x, int y) const { return isValid(x, y) ? grid[x][y].isRevealed : false; }
bool Board::isFlagged(int x, int y) const { return isValid(x, y) ? grid[x][y].isFlagged : false; }
int Board::getNeighborMines(int x, int y) const { return isValid(x, y) ? grid[x][y].neighborMines : 0; }

bool Board::isGameWon() const {
    if (gameOver) return false;
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            if (!grid[x][y].isMine && !grid[x][y].isRevealed) {
                return false;
            }
        }
    }
    return true;
}
