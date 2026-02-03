#pragma once

// Represents a single square on the minesweeper board
struct Cell {
    bool isMine = false;
    bool isRevealed = false;
    bool isFlagged = false;
    int neighborMines = 0; // Number of mines in the 8 surrounding squares
};
