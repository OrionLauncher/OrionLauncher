#include "Controller.h"
#include "Backend.h"
#include "MainWindow.h"

Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_backend(nullptr)
    , m_mainWindow(nullptr)
{
}

Controller::~Controller()
{
}

void Controller::setBackend(Backend *backend)
{
    if (m_backend) {
        disconnect(m_backend, nullptr, this, nullptr);
    }
    m_backend = backend;
    if (m_backend) {
        connect(m_backend, &Backend::progressUpdated,
                this, &Controller::onProgressUpdated);
        connect(m_backend, &Backend::operationFinished,
                this, &Controller::onOperationFinished);
    }
}

void Controller::setMainWindow(MainWindow *mainWindow)
{
    if (m_mainWindow) {
        disconnect(m_mainWindow, nullptr, this, nullptr);
    }
    m_mainWindow = mainWindow;
    if (m_mainWindow) {
        connect(m_mainWindow, &MainWindow::startButtonClicked,
                this, &Controller::handleStartButtonClicked);
        connect(m_mainWindow, &MainWindow::cancelButtonClicked,
                this, &Controller::handleCancelButtonClicked);
    }
}

void Controller::handleStartButtonClicked()
{
    if (m_backend) {
        m_backend->startOperation();
    }
}

void Controller::handleCancelButtonClicked()
{
    if (m_backend) {
        m_backend->cancelOperation();
    }
}

void Controller::onProgressUpdated(int progress)
{
    emit updateProgress(progress);
}

void Controller::onOperationFinished(bool success)
{
    emit operationFinished(success);
}
