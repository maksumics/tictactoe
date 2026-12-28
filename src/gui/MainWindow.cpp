#include "MainWindow.h"
#include <QFont>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Tic-Tac-Toe by SM v1.0");
    resize(340, 400);

    auto* central = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(central);

    statusLabel_ = new QLabel(this);
    statusLabel_->setAlignment(Qt::AlignCenter);
    QFont statusFont = statusLabel_->font();
    statusFont.setPointSize(14);
    statusFont.setBold(true);
    statusLabel_->setFont(statusFont);
    mainLayout->addWidget(statusLabel_);

    auto* gridLayout = new QGridLayout();
    gridLayout->setSpacing(6);

    QFont btnFont;
    btnFont.setPointSize(28);
    btnFont.setBold(true);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto* btn = new QPushButton("", this);
            btn->setFixedSize(90, 90);
            btn->setFont(btnFont);
            connect(btn, &QPushButton::clicked, this, [this, r, c]() {
                handleCellClick(r, c);
            });
            gridLayout->addWidget(btn, r, c);
            buttons_[r][c] = btn;
        }
    }
    mainLayout->addLayout(gridLayout);

    auto* resetBtn = new QPushButton("New Game", this);
    resetBtn->setMinimumHeight(36);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::resetGame);
    mainLayout->addWidget(resetBtn);

    setCentralWidget(central);
    updateUI();
}

void MainWindow::handleCellClick(int row, int col) {
    auto result = game_.makeMove(row, col);
    if (result.success) {
        updateUI();
    }
}

void MainWindow::resetGame() {
    game_.reset();
    updateUI();
}

void MainWindow::updateUI() {
    auto grid = game_.getBoardSnapshot();
    bool finished = (game_.getStatus() != tictactoe::GameStatus::InProgress);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto cell = grid[r][c];
            QString text = QString::fromStdString(tictactoe::playerToString(cell)).trimmed();
            buttons_[r][c]->setText(text);
            buttons_[r][c]->setEnabled(!finished && cell == tictactoe::Player::None);
        }
    }

    if (finished) {
        statusLabel_->setText(QString::fromStdString(tictactoe::statusToString(game_.getStatus())));
    } else {
        QString turn = QString::fromStdString(tictactoe::playerToString(game_.getCurrentPlayer()));
        statusLabel_->setText(QString("Turn: Player %1").arg(turn));
    }
}
