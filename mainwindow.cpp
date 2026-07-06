#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_controller(new Controller(this))
    , m_startButton(new QPushButton("启动", this))
    , m_stopButton(new QPushButton("停止", this))
    , m_appPathEdit(new QLineEdit(this))
{
    // Layout
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(new QLabel("应用程序路径:", this));
    inputLayout->addWidget(m_appPathEdit);
    mainLayout->addLayout(inputLayout);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_startButton);
    buttonLayout->addWidget(m_stopButton);
    mainLayout->addLayout(buttonLayout);

    // Connections: UI signals -> controller slots
    connect(m_startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    connect(m_stopButton, &QPushButton::clicked, this, &MainWindow::onStopClicked);

    // Connections: controller signals -> UI update (via MainWindow slots)
    connect(m_controller, &Controller::launchStarted, this, &MainWindow::onLaunchStarted);
    connect(m_controller, &Controller::launchFinished, this, &MainWindow::onLaunchFinished);
}

MainWindow::~MainWindow()
{
}

void MainWindow::onStartClicked()
{
    QString appPath = m_appPathEdit->text().trimmed();
    if (appPath.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入应用程序路径。");
        return;
    }
    m_controller->launchApplication(appPath);
}

void MainWindow::onStopClicked()
{
    m_controller->stopApplication();
}

void MainWindow::onLaunchStarted()
{
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    statusBar()->showMessage("正在启动...");
}

void MainWindow::onLaunchFinished(bool success, const QString &message)
{
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    statusBar()->showMessage(message);
    if (!success) {
        QMessageBox::critical(this, "错误", message);
    }
}
