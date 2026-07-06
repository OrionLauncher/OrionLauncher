#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QString>

class Controller : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString username READ username WRITE setUsername NOTIFY usernameChanged)
    Q_PROPERTY(QString password READ password WRITE setPassword NOTIFY passwordChanged)

public:
    explicit Controller(QObject *parent = nullptr);

    QString username() const;
    void setUsername(const QString &username);

    QString password() const;
    void setPassword(const QString &password);

public slots:
    void onLoginClicked();
    void onLogoutClicked();
    void onDataRequested(const QString &requestId);

signals:
    void usernameChanged();
    void passwordChanged();
    void loginResult(bool success, const QString &message);
    void logoutDone();
    void dataReceived(const QString &requestId, const QVariant &data);
    void errorOccurred(const QString &error);

private:
    QString m_username;
    QString m_password;

    void simulateLogin();
    void simulateDataFetch(const QString &requestId);
};

#endif // CONTROLLER_H
