#include "launchercontroller.h"
#include <QDebug>

LauncherController::LauncherController(QObject *parent)
    : QObject(parent), isRunning(false), currentStatus("Idle")
{
    // Initial status
    emit statusChanged(currentStatus);
}

LauncherController::~LauncherController()
{
    if (isRunning) {
        stopGame();
    }
}

void LauncherController::onStartClicked()
{
    if (!isRunning) {
        if (startGame()) {
            isRunning = true;
            emit gameStarted();
            updateStatus("Game is running");
        } else {
            emit errorOccurred("Failed to start game");
        }
    } else {
        emit errorOccurred("Game is already running");
    }
}

void LauncherController::onStopClicked()
{
    if (isRunning) {
        if (stopGame()) {
            isRunning = false;
            emit gameStopped();
            updateStatus("Game stopped");
        } else {
            emit errorOccurred("Failed to stop game");
        }
    } else {
        emit errorOccurred("Game is not running");
    }
}

void LauncherController::onSettingsChanged(const QString &key, const QVariant &value)
{
    // Handle settings update
    qDebug() << "Settings changed:" << key << "=" << value;
    // Update internal configuration
    emit statusChanged("Settings updated");
}

bool LauncherController::startGame()
{
    // Actual game start logic (placeholder)
    qDebug() << "Starting game...";
    return true;
}

bool LauncherController::stopGame()
{
    // Actual game stop logic (placeholder)
    qDebug() << "Stopping game...";
    return true;
}

void LauncherController::updateStatus(const QString &status)
{
    currentStatus = status;
    emit statusChanged(status);
}
