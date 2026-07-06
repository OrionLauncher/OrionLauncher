#include "Controller.h"
#include <QDebug>
#include <QTimer>

Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_isRunning(false)
{
}

Controller::~Controller()
{
}

void Controller::onStartProcess(const QString &params)
{
    if (m_isRunning)
    {
        emit errorOccurred(QStringLiteral("Process is already running."));
        return;
    }
    m_isRunning = true;
    m_currentParams = params;
    emit progressUpdated(0);
    qDebug() << "Starting process with params:" << params;
    // Simulate async operation
    QTimer::singleShot(1000, this, [this]() {
        processData(m_currentParams);
    });
}

void Controller::onStopProcess()
{
    if (!m_isRunning)
    {
        qDebug() << "No process is running.";
        return;
    }
    m_isRunning = false;
    emit progressUpdated(100);
    qDebug() << "Process stopped.";
}

void Controller::onSettingsChanged(const QString &key, const QString &value)
{
    qDebug() << "Settings changed:" << key << "=" << value;
    // Update internal settings, then maybe restart if needed
}

void Controller::processData(const QString &params)
{
    // Simulate data processing
    qDebug() << "Processing data...";
    emit progressUpdated(50);
    // Simulate successful response
    QString response = QStringLiteral("{\"result\":\"success\", \"data\":%1}").arg(params);
    handleResponse(response);
}

void Controller::sendRequest()
{
    // Stub for sending request to backend
    qDebug() << "Sending request...";
}

void Controller::handleResponse(const QString &response)
{
    emit dataReady(response);
    qDebug() << "Response handled:" << response;
    m_isRunning = false;
    emit progressUpdated(100);
}
