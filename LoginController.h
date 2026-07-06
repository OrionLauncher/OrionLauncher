#ifndef LOGINCONTROLLER_H
#define LOGINCONTROLLER_H

#include <QObject>
#include <QString>
#include <memory>

class IUserService;

class LoginController : public QObject
{
    Q_OBJECT
public:
    explicit LoginController(std::unique_ptr<IUserService> service, QObject *parent = nullptr);
    ~LoginController() override = default;

public slots:
    void onLoginRequested(const QString &username, const QString &password);
    void onLogoutRequested();

signals:
    void loginSucceeded(const QString &username);
    void loginFailed(const QString &errorMessage);
    void logoutCompleted();
    void operationError(const QString &errorMessage);

private:
    std::unique_ptr<IUserService> m_service;
};

#endif // LOGINCONTROLLER_H
