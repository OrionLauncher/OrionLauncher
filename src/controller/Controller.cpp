#include "Controller.h"
#include <QDebug>

Controller::Controller(QObject *parent)
    : QObject(parent)
{
    connectSignals();
}

void Controller::connectSignals()
{
    // Example: connect UI signals to controller slots
    // Assuming a main window with signals
    // connect(mainWindow, &MainWindow::userAction, this, &Controller::onUserAction);
}

void Controller::onUserAction()
{
    qDebug() << "User action triggered";
    emit requestData();
}

void Controller::onDataProcessed(const QString &result)
{
    qDebug() << "Data processed:" << result;
    emit dataReceived(result.toUtf8());
}
