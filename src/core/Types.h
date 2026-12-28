#pragma once

#include <string>

namespace tictactoe {

enum class Player {
    None,
    X,
    O
};

enum class GameStatus {
    InProgress,
    WonX,
    WonO,
    Draw
};

enum class MoveError {
    None,
    GameAlreadyFinished,
    OutOfBounds,
    CellOccupied,
    WrongTurn
};

// invalid move is normal in game, so return error no exception
struct MoveResult {
    bool success = false;
    MoveError error = MoveError::None;
    GameStatus status = GameStatus::InProgress;
    std::string message;
};

inline std::string playerToString(Player p) {
    switch (p) {
        case Player::X: return "X";
        case Player::O: return "O";
        default:        return " ";
    }
}

inline std::string statusToString(GameStatus s) {
    switch (s) {
        case GameStatus::InProgress: return "In Progress";
        case GameStatus::WonX:       return "Player X Wins";
        case GameStatus::WonO:       return "Player O Wins";
        case GameStatus::Draw:       return "Draw";
    }
    return "Unknown";
}

} // namespace tictactoe
