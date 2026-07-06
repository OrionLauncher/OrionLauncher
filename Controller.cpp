#include "Controller.h"
#include "Backend.h"

Controller::Controller(QObject *parent)
    : QObject(parent), m_backend(nullptr)
{
}

Controller::~Controller()
{
}

void Controller::setBackend(Backend *backend)
{
    if (m_backend) {
        // Disconnect old backend
        disconnect(m_backend, &Backend::loginResult, this, &Controller::onLoginResponse);
        disconnect(m_backend, &Backend::logoutResult, this, &Controller::onLogoutResponse);
        disconnect(m_backend, &Backend::dataReady, this, &Controller::onDataReceived);
    }

    m_backend = backend;

    if (m_backend) {
        // Connect signals from backend to controller slots
        connect(m_backend, &Backend::loginResult, this, &Controller::onLoginResponse);
        connect(m_backend, &Backend::logoutResult, this, &Controller::onLogoutResponse);
        connect(m_backend, &Backend::dataReady, this, &Controller::onDataReceived);

        // Connect controller signals to backend slots (if needed)
        connect(this, &Controller::requestLogin, m_backend, &Backend::login);
        connect(this, &Controller::requestLogout, m_backend, &Backend::logout);
        connect(this, &Controller::requestDataFetch, m_backend, &Backend::fetchData);
    }
}

void Controller::onLoginResponse(bool success, const QString &errorMessage)
{
    if (success) {
        // Update UI or state accordingly
        emit loginSuccessful();
    } else {
        emit loginFailed(errorMessage);
    }
}

void Controller::onLogoutResponse(bool success)
{
    if (success) {
        emit logoutSuccessful();
    } else {
        emit logoutFailed();
    }
}

void Controller::onDataReceived(const QByteArray &data)
{
    // Process data and notify frontend
    emit dataProcessed(data);
}

// Additional signals can be defined in header
