#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include "launchercontroller.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUI();
    void connectSignals();

    LauncherController *controller;
    QPushButton *startButton;
    QPushButton *stopButton;
    QLabel *statusLabel;
};

#endif // MAINWINDOW_H
