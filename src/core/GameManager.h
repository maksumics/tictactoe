#pragma once

#include "Game.h"
#include <cstddef>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

namespace tictactoe {

/* Keeps many simultaneous games, each found by its ID; Mutex protects only
the map, so a move in one game never blocks another one */

class GameManager {
public:
    // nullptr if id already exists
    std::shared_ptr<Game> createGame(const std::string& gameId);
    // nullptr if id not found
    std::shared_ptr<Game> getGame(const std::string& gameId) const;
    bool removeGame(const std::string& gameId);
    std::size_t activeGameCount() const;

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::shared_ptr<Game>> games_;
};

} // namespace tictactoe
