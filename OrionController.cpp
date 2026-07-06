#include "OrionController.h"
#include <QDebug>

OrionController::OrionController(QObject *parent)
    : QObject(parent)
    , isRunning(false)
{
    qDebug() << "OrionController initialized";
}

OrionController::~OrionController()
{
    stopProcess();
}

void OrionController::startProcess(const QVariantMap &params)
{
    if (isRunning) {
        emit errorOccurred("Process already running");
        return;
    }

    // 模拟启动过程
    qDebug() << "Starting process with params:" << params;
    isRunning = true;
    emit processStarted();
    emitStatus("running");
}

void OrionController::stopProcess()
{
    if (!isRunning) {
        qDebug() << "Process not running, nothing to stop";
        return;
    }

    // 模拟停止过程
    qDebug() << "Stopping process...";
    isRunning = false;
    emit processStopped();
    emitStatus("stopped");
}

void OrionController::handleFrontendRequest(const QString &action, const QVariantMap &data)
{
    if (action == "start") {
        startProcess(data);
    } else if (action == "stop") {
        stopProcess();
    } else {
        emit errorOccurred("Unknown action: " + action);
    }
}

void OrionController::emitStatus(const QString &status)
{
    emit statusChanged(status);
}
