#ifndef ORIONLAUNCHER_CONTROLLER_H
#define ORIONLAUNCHER_CONTROLLER_H

#include <QObject>

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

public slots:
    void onLaunchClicked();
    void onSettingsClicked();

signals:
    void launchStarted();
    void launchFinished(bool success, const QString &message);
    void statusUpdated(const QString &status);

private:
    void performLaunch();
};

#endif // ORIONLAUNCHER_CONTROLLER_H
