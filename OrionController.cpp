#include "OrionController.h"
#include <QJsonObject>
#include <QVariantMap>
#include <QDebug>

OrionController::OrionController(QObject *parent)
    : QObject(parent)
{
}

OrionController::~OrionController()
{
}

void OrionController::onUserAction(const QString &action, const QVariantMap &params)
{
    qDebug() << "Controller: User action received:" << action << params;
    processAction(action, params);
}

void OrionController::onBackendResponse(const QJsonObject &response)
{
    qDebug() << "Controller: Backend response received:" << response;
    emit dataReceived(response);
}

void OrionController::onTimeout()
{
    qDebug() << "Controller: Timeout occurred";
    emit errorOccurred("Request timed out");
}

void OrionController::processAction(const QString &action, const QVariantMap &params)
{
    if (action == "fetchData") {
        QString endpoint = params.value("endpoint").toString();
        emit requestData(endpoint);
        emit statusChanged("Fetching data...");
    } else if (action == "submitForm") {
        QJsonObject data;
        // Convert params to JSON and emit
        emit requestData("submit");
        emit statusChanged("Submitting form...");
    } else {
        emit errorOccurred("Unknown action: " + action);
    }
}
