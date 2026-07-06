#ifndef LAUNCHERCONTROLLER_H
#define LAUNCHERCONTROLLER_H

#include <QObject>
#include <QString>

class LauncherController : public QObject
{
    Q_OBJECT

public:
    explicit LauncherController(QObject *parent = nullptr);
    ~LauncherController();

signals:
    void statusChanged(const QString &status);
    void gameStarted();
    void gameStopped();
    void errorOccurred(const QString &error);

public slots:
    void onStartClicked();
    void onStopClicked();
    void onSettingsChanged(const QString &key, const QVariant &value);

private:
    bool startGame();
    bool stopGame();
    void updateStatus(const QString &status);

    bool isRunning;
    QString currentStatus;
};

#endif // LAUNCHERCONTROLLER_H
