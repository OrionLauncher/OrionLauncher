#include "LoginController.h"
#include "IUserService.h"

LoginController::LoginController(std::unique_ptr<IUserService> service, QObject *parent)
    : QObject(parent)
    , m_service(std::move(service))
{
    if (!m_service) {
        qFatal("LoginController requires a valid IUserService instance");
    }
}

void LoginController::onLoginRequested(const QString &username, const QString &password)
{
    if (username.isEmpty() || password.isEmpty()) {
        emit loginFailed("Username and password cannot be empty");
        return;
    }

    try {
        bool success = m_service->authenticate(username, password);
        if (success) {
            emit loginSucceeded(username);
        } else {
            emit loginFailed("Invalid credentials");
        }
    } catch (const std::exception &e) {
        emit operationError(QString::fromStdString(e.what()));
    }
}

void LoginController::onLogoutRequested()
{
    try {
        m_service->logout();
        emit logoutCompleted();
    } catch (const std::exception &e) {
        emit operationError(QString::fromStdString(e.what()));
    }
}
