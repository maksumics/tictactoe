#include "GameManager.h"

namespace tictactoe {

std::shared_ptr<Game> GameManager::createGame(const std::string& gameId) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto game = std::make_shared<Game>();
    const bool inserted = games_.try_emplace(gameId, game).second;
    return inserted ? game : nullptr;
}

std::shared_ptr<Game> GameManager::getGame(const std::string& gameId) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = games_.find(gameId);
    if (it != games_.end()) {
        return it->second;
    }
    return nullptr;
}

bool GameManager::removeGame(const std::string& gameId) {
    std::lock_guard<std::mutex> lock(mutex_);
    return games_.erase(gameId) > 0;
}

std::size_t GameManager::activeGameCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return games_.size();
}

} // namespace tictactoe
