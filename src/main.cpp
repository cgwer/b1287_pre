/*
 * Refactored Minesweeper Entry Point
 * 
 * Changes made:
 * - Separated logic into Board class (Model) and Game class (View/Controller).
 * - Removed global variables and raw pointers (replaced with std::vector).
 * - Improved mine placement algorithm to be deterministic and efficient.
 * - Fixed memory management issues.
 */
#include "Game.h"

int main() {
    Game game;
    game.run();
    return 0;
}
