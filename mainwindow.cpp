#include "mainwindow.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    controller = new LauncherController(this);
    setupUI();
    connectSignals();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    auto *centralWidget = new QWidget(this);
    auto *layout = new QVBoxLayout(centralWidget);

    startButton = new QPushButton("Start Game", this);
    stopButton = new QPushButton("Stop Game", this);
    statusLabel = new QLabel("Idle", this);

    layout->addWidget(statusLabel);
    layout->addWidget(startButton);
    layout->addWidget(stopButton);

    setCentralWidget(centralWidget);
}

void MainWindow::connectSignals()
{
    // Connect UI buttons to controller slots
    connect(startButton, &QPushButton::clicked, controller, &LauncherController::onStartClicked);
    connect(stopButton, &QPushButton::clicked, controller, &LauncherController::onStopClicked);

    // Connect controller signals to UI updates
    connect(controller, &LauncherController::statusChanged, statusLabel, &QLabel::setText);
    connect(controller, &LauncherController::gameStarted, this, [this]() {
        statusLabel->setStyleSheet("QLabel { color : green; }");
    });
    connect(controller, &LauncherController::gameStopped, this, [this]() {
        statusLabel->setStyleSheet("QLabel { color : red; }");
    });
    connect(controller, &LauncherController::errorOccurred, this, [this](const QString &error) {
        statusLabel->setText(error);
        statusLabel->setStyleSheet("QLabel { color : red; }");
    });
}
