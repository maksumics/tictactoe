cmake_minimum_required(VERSION 3.16)
project(TicTacToe VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_GUI "Build optional Qt Widgets GUI if Qt6/Qt5 is found" ON)
option(BUILD_TESTS "Build unit tests" ON)

# 1. Core Backend Library (Zero external dependencies)
add_library(tictactoe_core STATIC
    src/core/Board.cpp
    src/core/Game.cpp
    src/core/GameManager.cpp
)
target_include_directories(tictactoe_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/core)

if(MSVC)
    target_compile_options(tictactoe_core PRIVATE /W4)
else()
    target_compile_options(tictactoe_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

find_package(Threads REQUIRED)
target_link_libraries(tictactoe_core PUBLIC Threads::Threads)

# 2. CLI Demo Executable
add_executable(tictactoe_cli src/cli/main.cpp)
target_link_libraries(tictactoe_cli PRIVATE tictactoe_core)

# 3. Unit Tests
if(BUILD_TESTS)
    enable_testing()
    add_executable(tictactoe_tests tests/test_tictactoe.cpp)
    target_link_libraries(tictactoe_tests PRIVATE tictactoe_core)
    add_test(NAME TicTacToeUnitTests COMMAND tictactoe_tests)
endif()

# 4. Optional Qt Widgets GUI
if(BUILD_GUI)
    find_package(Qt6 COMPONENTS Widgets QUIET)
    if(Qt6_FOUND)
        set(CMAKE_AUTOMOC ON)
        add_executable(tictactoe_gui WIN32 MACOSX_BUNDLE
            src/gui/main.cpp
            src/gui/MainWindow.cpp
            src/gui/MainWindow.h
        )
        target_link_libraries(tictactoe_gui PRIVATE tictactoe_core Qt6::Widgets)
        message(STATUS "Qt6 found: tictactoe_gui target enabled.")
    else()
        find_package(Qt5 COMPONENTS Widgets QUIET)
        if(Qt5_FOUND)
            set(CMAKE_AUTOMOC ON)
            add_executable(tictactoe_gui WIN32 MACOSX_BUNDLE
                src/gui/main.cpp
                src/gui/MainWindow.cpp
                src/gui/MainWindow.h
            )
            target_link_libraries(tictactoe_gui PRIVATE tictactoe_core Qt5::Widgets)
            message(STATUS "Qt5 found: tictactoe_gui target enabled.")
        else()
            message(STATUS "Qt not found: skipping tictactoe_gui target. Core, CLI, and tests will still build.")
        endif()
    endif()
endif()
