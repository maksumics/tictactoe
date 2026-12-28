#include "Game.h"

namespace tictactoe {

Game::Game()
    : currentPlayer_(Player::X), status_(GameStatus::InProgress) {}

void Game::reset() {
    std::lock_guard<std::mutex> lock(mutex_);
    board_.reset();
    currentPlayer_ = Player::X;
    status_ = GameStatus::InProgress;
}

MoveResult Game::makeMove(int row, int col) {
    std::lock_guard<std::mutex> lock(mutex_);
    return applyMoveLocked(currentPlayer_, row, col);
}

MoveResult Game::makeMove(Player player, int row, int col) {
    std::lock_guard<std::mutex> lock(mutex_);
    return applyMoveLocked(player, row, col);
}

MoveResult Game::applyMoveLocked(Player player, int row, int col) {
    if (status_ != GameStatus::InProgress) {
        return {false, MoveError::GameAlreadyFinished, status_, "Game has already finished."};
    }
    if (player != currentPlayer_) {
        return {false, MoveError::WrongTurn, status_, "It is not this player's turn."};
    }
    if (!board_.isInBounds(row, col)) {
        return {false, MoveError::OutOfBounds, status_, "Move is outside the board."};
    }
    if (board_.getCell(row, col) != Player::None) {
        return {false, MoveError::CellOccupied, status_, "Selected cell is already occupied."};
    }

    board_.setCell(row, col, player);

    Player winner = board_.checkWinner();
    if (winner == Player::X) {
        status_ = GameStatus::WonX;
    } else if (winner == Player::O) {
        status_ = GameStatus::WonO;
    } else if (board_.isFull()) {
        status_ = GameStatus::Draw;
    } else {
        currentPlayer_ = (currentPlayer_ == Player::X) ? Player::O : Player::X;
    }

    return {true, MoveError::None, status_, statusToString(status_)};
}

GameStatus Game::getStatus() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return status_;
}

Player Game::getCurrentPlayer() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return currentPlayer_;
}

Board::Grid Game::getBoardSnapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return board_.getGrid();
}

} // namespace tictactoe
