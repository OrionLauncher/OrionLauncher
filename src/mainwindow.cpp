#include "mainwindow.h"
#include "controller.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    controller = new Controller(this);
    connectSignals();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    auto *centralWidget = new QWidget(this);
    auto *layout = new QVBoxLayout(centralWidget);

    launchButton = new QPushButton("启动", this);
    settingsButton = new QPushButton("设置", this);
    statusLabel = new QLabel("就绪", this);

    layout->addWidget(launchButton);
    layout->addWidget(settingsButton);
    layout->addWidget(statusLabel);

    setCentralWidget(centralWidget);
}

void MainWindow::connectSignals()
{
    // 按钮点击 -> controller槽
    connect(launchButton, &QPushButton::clicked, controller, &Controller::onLaunchClicked);
    connect(settingsButton, &QPushButton::clicked, controller, &Controller::onSettingsClicked);

    // controller信号 -> UI更新
    connect(controller, &Controller::launchStarted, this, &MainWindow::onLaunchStarted);
    connect(controller, &Controller::launchFinished, this, &MainWindow::onLaunchFinished);
    connect(controller, &Controller::statusUpdated, this, &MainWindow::onStatusUpdated);
}

void MainWindow::onLaunchStarted()
{
    statusLabel->setText("正在启动...");
    launchButton->setEnabled(false);
}

void MainWindow::onLaunchFinished(bool success, const QString &message)
{
    if (success) {
        statusLabel->setText("启动成功");
    } else {
        statusLabel->setText("启动失败: " + message);
        QMessageBox::warning(this, "错误", message);
    }
    launchButton->setEnabled(true);
}

void MainWindow::onStatusUpdated(const QString &status)
{
    statusLabel->setText(status);
}
