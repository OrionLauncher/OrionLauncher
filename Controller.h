#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>

class Backend;

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

    void setBackend(Backend *backend);

signals:
    void requestLogin(const QString &username, const QString &password);
    void requestLogout();
    void requestDataFetch(const QString &endpoint);

public slots:
    void onLoginResponse(bool success, const QString &errorMessage);
    void onLogoutResponse(bool success);
    void onDataReceived(const QByteArray &data);

private:
    Backend *m_backend;
};

#endif // CONTROLLER_H
