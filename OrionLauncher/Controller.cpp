#include "Controller.h"

Controller::Controller(View *view, Backend *backend, QObject *parent)
    : QObject(parent)
    , m_view(view)
    , m_backend(backend)
{
    // Connect UI signals to controller slots
    connect(m_view, &View::loginClicked, this, &Controller::onLoginClicked);
    connect(m_view, &View::logoutClicked, this, &Controller::onLogoutClicked);

    // Connect backend signals to controller slots
    connect(m_backend, &Backend::loginResult, this, &Controller::onBackendLoginResult);
    connect(m_backend, &Backend::dataUpdated, this, &Controller::onBackendDataUpdated);
}

Controller::~Controller()
{
    // Cleanup if necessary
}

void Controller::onLoginClicked(const QString &username, const QString &password)
{
    // Validate input or prepare data
    m_backend->login(username, password);
}

void Controller::onLogoutClicked()
{
    m_backend->logout();
}

void Controller::onBackendLoginResult(bool success)
{
    if (success) {
        m_view->showMainScreen();
    } else {
        m_view->showLoginError("Invalid credentials");
    }
}

void Controller::onBackendDataUpdated(const QVariantMap &data)
{
    m_view->updateDataDisplay(data);
}
