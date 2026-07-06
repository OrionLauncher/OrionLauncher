#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QProcess>

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

signals:
    void launchStarted();
    void launchFinished(bool success, const QString &message);
    void launchProgress(int percent);

public slots:
    void launchApplication(const QString &appPath, const QStringList &args = {});
    void stopApplication();

private slots:
    void onProcessStarted();
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessErrorOccurred(QProcess::ProcessError error);

private:
    QProcess *m_process;
};

#endif // CONTROLLER_H
