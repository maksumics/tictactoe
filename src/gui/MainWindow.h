#pragma once

#include "Game.h"
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <array>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void handleCellClick(int row, int col);
    void resetGame();

private:
    void updateUI();

    tictactoe::Game game_;
    QLabel* statusLabel_;
    std::array<std::array<QPushButton*, 3>, 3> buttons_;
};
