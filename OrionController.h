#ifndef ORIONCONTROLLER_H
#define ORIONCONTROLLER_H

#include <QObject>
#include <QString>

class OrionController : public QObject
{
    Q_OBJECT

public:
    explicit OrionController(QObject *parent = nullptr);
    ~OrionController();

signals:
    void requestData(const QString &endpoint);
    void dataReceived(const QJsonObject &data);
    void errorOccurred(const QString &errorMessage);
    void progressUpdated(int percent);
    void statusChanged(const QString &status);

public slots:
    void onUserAction(const QString &action, const QVariantMap &params);
    void onBackendResponse(const QJsonObject &response);
    void onTimeout();

private:
    void processAction(const QString &action, const QVariantMap &params);
};

#endif // ORIONCONTROLLER_H
