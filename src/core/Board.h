#pragma once

#include "Types.h"
#include <array>

namespace tictactoe {

// The 3x3 grid
class Board {
public:
    static constexpr int kSize = 3;
    using Grid = std::array<std::array<Player, kSize>, kSize>;

    Board();

    void reset();
    bool isInBounds(int row, int col) const;
    Player getCell(int row, int col) const;
    bool setCell(int row, int col, Player player);
    bool isFull() const;
    Player checkWinner() const;
    const Grid& getGrid() const;

private:
    Grid grid_;
    int movesCount_;
};

} // namespace tictactoe
