#include "Controller.h"
#include <QDebug>

Controller::Controller(QObject *parent)
    : QObject(parent)
{
}

void Controller::onActionTriggered()
{
    qDebug() << "Action triggered, requesting data...";
    emit requestData();
}

void Controller::onDataReceived(const QString &data)
{
    m_data = data;
    qDebug() << "Data received:" << data;
    emit updateUI(data);
}
