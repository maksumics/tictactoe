# Tic-Tac-Toe

A simple Tic-Tac-Toe game for two players, written in C++17. It can be played in the terminal or in a small Qt window.

## Design

The game logic is in `src/core` and does not depend on Qt, so it is easy to test and reuse. `Board` holds the grid and checks for a win, and `Game` handles turns, invalid moves and the result.

The app plays one game at a time. `GameManager` shows how the backend can support many games at once: each game has its own ID and its own lock, so games do not block each other. It is covered by the tests.

## Build

Requires CMake 3.16+ and a C++17 compiler. Qt 5 or 6 is optional and only needed for the window version.

```bash
cmake -B build
cmake --build build
```

## Run

```bash
./build/tictactoe_cli             # terminal game
open build/tictactoe_gui.app      # Qt window on macOS
./build/tictactoe_gui             # Qt window on Linux
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

The tests cover wins, draws, invalid moves and several threads playing at the same time.
