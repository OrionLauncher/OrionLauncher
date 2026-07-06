#ifndef ORIONLAUNCHER_MAINWINDOW_H
#define ORIONLAUNCHER_MAINWINDOW_H

#include <QMainWindow>

class QPushButton;
class QLabel;
class Controller;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLaunchStarted();
    void onLaunchFinished(bool success, const QString &message);
    void onStatusUpdated(const QString &status);

private:
    void setupUI();
    void connectSignals();

    QPushButton *launchButton;
    QPushButton *settingsButton;
    QLabel *statusLabel;
    Controller *controller;
};

#endif // ORIONLAUNCHER_MAINWINDOW_H
