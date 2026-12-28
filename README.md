# Tic-Tac-Toe

Classic 3x3 Tic-Tac-Toe for two players on the same machine. C++17, playable in the terminal or in a small Qt window.

## Build and run

You need CMake 3.16+ and a C++17 compiler. Qt (5 or 6) is optional, if it's not found you just don't get the GUI.

```bash
cmake -B build
cmake --build build

./build/tictactoe_cli           # terminal
open build/tictactoe_gui.app    # GUI on macOS
./build/tictactoe_gui           # GUI on Linux
```

On Windows with Visual Studio:

```bat
cmake -B build
cmake --build build --config Release

build\Release\tictactoe_cli.exe
build\Release\tictactoe_gui.exe
```

For the GUI on Windows, CMake has to find Qt (`-DCMAKE_PREFIX_PATH=C:\Qt\<version>\<compiler>`), and Qt's `bin` folder has to be in `PATH` when you run it.

## How to play

X goes first. In the GUI just click a cell. In the terminal, type row and column from 1 to 3, so `2 2` is the center. When the game is over you can start a new one or quit.

## How it's organized

```
src/core   game logic, plain C++, no Qt
src/cli    terminal version
src/gui    Qt version
tests      tests for the core
```

- `Board` - the grid and the win check
- `Game` - turns, move validation, who won
- `GameManager` - keeps multiple games, each found by id

Using the core from code looks like this:

```cpp
GameManager manager;
auto game = manager.createGame("game-1");   // nullptr if the id is taken

auto result = game->makeMove(Player::X, 1, 1);   // 0-based, so this is the center
if (!result.success) {
    std::cout << result.message << "\n";
}
```

## Some decisions

**No Qt in the core.** Both the CLI and the GUI use the same `Game` class, and the tests don't need Qt at all.

**Invalid moves don't throw.** Picking a taken cell is normal in a game, so `makeMove` returns a result with the reason instead.

**Multiple games.** The app plays one game at a time, so it uses `Game` directly and `GameManager` is only used in the tests. It's there to show how this would work on a server, for example. Every game has its own mutex, so a move in one game doesn't block the others.

**Win check is simple on purpose.** After each move it goes through all rows, columns and diagonals. On a 3x3 board there's nothing to gain from something smarter.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

With Visual Studio add `-C Release`.

The tests cover wins, draws, invalid moves, and a few threading cases, like 8 threads going for the same cell where only one can get it. No test framework, just a small `CHECK` macro, because `assert` does nothing in release builds.

## CI

GitHub Actions builds the core and the terminal version and runs the tests on Linux, Windows and macOS on every push. The GUI is not built there. The config is in `.github/workflows/ci.yml`.

## Possibilities

- a network layer on top of `GameManager`, so two people could play from different machines
