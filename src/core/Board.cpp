#include "Board.h"

namespace tictactoe {

Board::Board() {
    reset();
}

void Board::reset() {
    for (auto& row : grid_) {
        row.fill(Player::None);
    }
    movesCount_ = 0;
}

bool Board::isInBounds(int row, int col) const {
    return row >= 0 && row < kSize && col >= 0 && col < kSize;
}

Player Board::getCell(int row, int col) const {
    if (!isInBounds(row, col)) {
        return Player::None;
    }
    return grid_[row][col];
}

bool Board::setCell(int row, int col, Player player) {
    if (!isInBounds(row, col) || player == Player::None || grid_[row][col] != Player::None) {
        return false;
    }
    grid_[row][col] = player;
    ++movesCount_;
    return true;
}

bool Board::isFull() const {
    return movesCount_ == kSize * kSize;
}

Player Board::checkWinner() const {
    // rows and columns
    for (int i = 0; i < kSize; ++i) {
        if (grid_[i][0] != Player::None &&
            grid_[i][0] == grid_[i][1] &&
            grid_[i][1] == grid_[i][2]) {
            return grid_[i][0];
        }
        if (grid_[0][i] != Player::None &&
            grid_[0][i] == grid_[1][i] &&
            grid_[1][i] == grid_[2][i]) {
            return grid_[0][i];
        }
    }

    // diagonals
    if (grid_[0][0] != Player::None &&
        grid_[0][0] == grid_[1][1] &&
        grid_[1][1] == grid_[2][2]) {
        return grid_[0][0];
    }
    if (grid_[0][2] != Player::None &&
        grid_[0][2] == grid_[1][1] &&
        grid_[1][1] == grid_[2][0]) {
        return grid_[0][2];
    }

    return Player::None;
}

const Board::Grid& Board::getGrid() const {
    return grid_;
}

} // namespace tictactoe
