#include "controller.h"
#include <QDebug>

Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_process(new QProcess(this))
{
    connect(m_process, &QProcess::started, this, &Controller::onProcessStarted);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &Controller::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred, this, &Controller::onProcessErrorOccurred);
}

Controller::~Controller()
{
    if (m_process->state() != QProcess::NotRunning) {
        m_process->kill();
        m_process->waitForFinished(3000);
    }
}

void Controller::launchApplication(const QString &appPath, const QStringList &args)
{
    if (m_process->state() != QProcess::NotRunning) {
        emit launchFinished(false, "Application is already running.");
        return;
    }
    emit launchStarted();
    m_process->start(appPath, args);
}

void Controller::stopApplication()
{
    if (m_process->state() == QProcess::Running) {
        m_process->terminate();
        if (!m_process->waitForFinished(5000)) {
            m_process->kill();
        }
    }
}

void Controller::onProcessStarted()
{
    qDebug() << "Process started.";
}

void Controller::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    bool success = (exitStatus == QProcess::NormalExit && exitCode == 0);
    QString msg = success ? "Application exited successfully." : QString("Application exited with code %1").arg(exitCode);
    emit launchFinished(success, msg);
}

void Controller::onProcessErrorOccurred(QProcess::ProcessError error)
{
    QString msg;
    switch (error) {
    case QProcess::FailedToStart:
        msg = "Failed to start application.";
        break;
    case QProcess::Crashed:
        msg = "Application crashed.";
        break;
    case QProcess::Timedout:
        msg = "Operation timed out.";
        break;
    default:
        msg = "Unknown error.";
        break;
    }
    emit launchFinished(false, msg);
}
