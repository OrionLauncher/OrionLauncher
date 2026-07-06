#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include "controller.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartClicked();
    void onStopClicked();
    void onLaunchStarted();
    void onLaunchFinished(bool success, const QString &message);

private:
    Controller *m_controller;
    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QLineEdit *m_appPathEdit;
};

#endif // MAINWINDOW_H
