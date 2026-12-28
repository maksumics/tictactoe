#pragma once

#include "Board.h"
#include "Types.h"
#include <mutex>

namespace tictactoe {

// one match, two players
// different games never block each other
class Game {
public:
    Game();

    void reset();
    // Plays for whoevers turn it is
    MoveResult makeMove(int row, int col);
    // plays for given player, WrongTurn if not their turn
    MoveResult makeMove(Player player, int row, int col);
    GameStatus getStatus() const;
    Player getCurrentPlayer() const;
    Board::Grid getBoardSnapshot() const;

private:
    // mutex_ must be locked before calling this
    MoveResult applyMoveLocked(Player player, int row, int col);

    mutable std::mutex mutex_;
    Board board_;
    Player currentPlayer_;
    GameStatus status_;
};

} // namespace tictactoe
