#include "Game.h"
#include "GameManager.h"
#include <atomic>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

using namespace tictactoe;

static std::atomic<int> failures{0};

// instead of assert, because release removal
static void check(bool condition, const char* expression, int line) {
    if (!condition) {
        ++failures;
        std::cerr << "[FAIL] line " << line << ": " << expression << "\n";
    }
}

#define CHECK(expression) check(static_cast<bool>(expression), #expression, __LINE__)

static void run(const char* name, void (*test)()) {
    const int before = failures;
    test();
    std::cout << (failures == before ? "[PASS] " : "[FAIL] ") << name << "\n";
}

// x wins with top row, no moves after that
static void testRowWin() {
    Game game;
    CHECK(game.makeMove(0, 0).success);
    CHECK(game.makeMove(1, 0).success);
    CHECK(game.makeMove(0, 1).success);
    CHECK(game.makeMove(1, 1).success);
    auto res = game.makeMove(0, 2);
    CHECK(res.success);
    CHECK(res.status == GameStatus::WonX);
    CHECK(!game.makeMove(2, 2).success);
}

// o wins with middle column
static void testColumnWin() {
    Game game;
    CHECK(game.makeMove(0, 0).success);
    CHECK(game.makeMove(0, 1).success);
    CHECK(game.makeMove(1, 0).success);
    CHECK(game.makeMove(1, 1).success);
    CHECK(game.makeMove(2, 2).success);
    auto res = game.makeMove(2, 1);
    CHECK(res.success);
    CHECK(res.status == GameStatus::WonO);
}

// x wins on both diagonals
static void testDiagonalWins() {
    Game game;
    CHECK(game.makeMove(0, 0).success);
    CHECK(game.makeMove(0, 1).success);
    CHECK(game.makeMove(1, 1).success);
    CHECK(game.makeMove(0, 2).success);
    auto res = game.makeMove(2, 2);
    CHECK(res.success);
    CHECK(res.status == GameStatus::WonX);

    game.reset();
    CHECK(game.makeMove(0, 2).success);
    CHECK(game.makeMove(0, 0).success);
    CHECK(game.makeMove(1, 1).success);
    CHECK(game.makeMove(1, 0).success);
    res = game.makeMove(2, 0);
    CHECK(res.success);
    CHECK(res.status == GameStatus::WonX);
}

// full board, no winner
static void testDraw() {
    Game game;
    CHECK(game.makeMove(0, 0).success);
    CHECK(game.makeMove(0, 1).success);
    CHECK(game.makeMove(0, 2).success);
    CHECK(game.makeMove(1, 1).success);
    CHECK(game.makeMove(1, 0).success);
    CHECK(game.makeMove(1, 2).success);
    CHECK(game.makeMove(2, 1).success);
    CHECK(game.makeMove(2, 0).success);
    auto res = game.makeMove(2, 2);
    CHECK(res.success);
    CHECK(res.status == GameStatus::Draw);
}

// out of board, wrong turn, cell already taken
static void testInvalidMoves() {
    Game game;
    CHECK(game.makeMove(-1, 0).error == MoveError::OutOfBounds);
    CHECK(game.makeMove(3, 3).error == MoveError::OutOfBounds);
    CHECK(game.makeMove(Player::O, 0, 0).error == MoveError::WrongTurn);

    CHECK(game.makeMove(Player::X, 1, 1).success);
    CHECK(game.makeMove(Player::O, 1, 1).error == MoveError::CellOccupied);
}

// 20 games on 20 threads, all finish ok
static void testConcurrentGames() {
    GameManager manager;
    constexpr int kNumGames = 20;
    std::vector<std::thread> threads;

    for (int i = 0; i < kNumGames; ++i) {
        threads.emplace_back([&manager, i]() {
            std::string id = "game_" + std::to_string(i);
            auto game = manager.createGame(id);
            game->makeMove(0, 0);
            game->makeMove(1, 0);
            game->makeMove(0, 1);
            game->makeMove(1, 1);
            auto res = game->makeMove(0, 2);
            CHECK(res.status == GameStatus::WonX);
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    CHECK(manager.activeGameCount() == kNumGames);
    CHECK(manager.removeGame("game_0"));
    CHECK(manager.activeGameCount() == kNumGames - 1);
}

// same id cant overwrite existing game
static void testDuplicateGameId() {
    GameManager manager;
    auto original = manager.createGame("match");
    CHECK(original != nullptr);
    CHECK(original->makeMove(Player::X, 1, 1).success);

    CHECK(manager.createGame("match") == nullptr);
    CHECK(manager.getGame("match") == original);
    CHECK(manager.activeGameCount() == 1);
    CHECK(original->getBoardSnapshot()[1][1] == Player::X);

    CHECK(manager.removeGame("match"));
    CHECK(manager.getGame("match") == nullptr);
    CHECK(manager.createGame("match") != nullptr);
}

// 8 threads want same cell, only one gets it
static void testContendedCell() {
    constexpr int kRounds = 100;
    constexpr int kThreads = 8;

    for (int round = 0; round < kRounds; ++round) {
        Game game;
        std::atomic<bool> start{false};
        std::atomic<int> successes{0};
        std::atomic<int> wrongTurns{0};
        std::vector<std::thread> threads;

        for (int i = 0; i < kThreads; ++i) {
            threads.emplace_back([&]() {
                while (!start) {
                    std::this_thread::yield();
                }
                const auto result = game.makeMove(Player::X, 1, 1);
                if (result.success) {
                    ++successes;
                } else if (result.error == MoveError::WrongTurn) {
                    ++wrongTurns;
                }
            });
        }
        start = true;
        for (auto& thread : threads) {
            thread.join();
        }

        CHECK(successes == 1);
        CHECK(wrongTurns == kThreads - 1);
        CHECK(game.getBoardSnapshot()[1][1] == Player::X);
        CHECK(game.getCurrentPlayer() == Player::O);
    }
}

int main() {
    run("testRowWin", testRowWin);
    run("testColumnWin", testColumnWin);
    run("testDiagonalWins", testDiagonalWins);
    run("testDraw", testDraw);
    run("testInvalidMoves", testInvalidMoves);
    run("testConcurrentGames", testConcurrentGames);
    run("testDuplicateGameId", testDuplicateGameId);
    run("testContendedCell", testContendedCell);

    if (failures != 0) {
        std::cerr << "\n" << failures << " check(s) failed.\n";
        return 1;
    }
    std::cout << "\nAll unit tests passed!\n";
    return 0;
}
