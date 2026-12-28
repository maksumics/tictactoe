#include "Game.h"
#include <iostream>
#include <limits>
#include <string>

using namespace tictactoe;

static void printBoard(const Board::Grid& grid) {
    std::cout << "\n    1   2   3\n";
    for (int r = 0; r < Board::kSize; ++r) {
        std::cout << "  +---+---+---+\n";
        std::cout << r + 1 << " | " << playerToString(grid[r][0])
                  << " | " << playerToString(grid[r][1])
                  << " | " << playerToString(grid[r][2]) << " |\n";
    }
    std::cout << "  +---+---+---+\n\n";
}

// false when input is closed
static bool playGame(Game& game) {
    while (game.getStatus() == GameStatus::InProgress) {
        printBoard(game.getBoardSnapshot());
        std::cout << "Player " << playerToString(game.getCurrentPlayer()) << ", enter move (row col): ";

        int row = 0, col = 0;
        if (!(std::cin >> row >> col)) {
            // stop on ctrl+d, otherwise endless loop
            if (std::cin.eof() || std::cin.bad()) {
                std::cout << "\nInput closed. Exiting.\n";
                return false;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers (1-3).\n";
            continue;
        }

        // user enters 1-3, board uses 0-2
        MoveResult result = game.makeMove(row - 1, col - 1);
        if (!result.success) {
            std::cout << "Error: " << result.message << "\n";
        }
    }

    printBoard(game.getBoardSnapshot());
    std::cout << "Game Over! Result: " << statusToString(game.getStatus()) << "\n";
    return true;
}

static bool askNewGame() {
    std::string answer;
    while (true) {
        std::cout << "\nNew game or quit? (n/q): ";
        if (!(std::cin >> answer)) {
            return false;
        }
        if (answer == "n" || answer == "N") {
            return true;
        }
        if (answer == "q" || answer == "Q") {
            return false;
        }
        std::cout << "Please enter n or q.\n";
    }
}

int main() {
    Game game;
    std::cout << "=== Tic-Tac-Toe ===\n";
    std::cout << "Enter row and column (1-3). Example: 2 2\n";

    while (playGame(game) && askNewGame()) {
        game.reset();
    }
    std::cout << "bye..\n";
    return 0;
}
