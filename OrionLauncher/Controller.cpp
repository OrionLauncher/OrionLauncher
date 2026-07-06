#include "Controller.h"
#include <QDebug>
#include <QTimer>

Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_username("")
    , m_password("")
{
    // 连接信号槽（示例）
    connect(this, &Controller::loginResult, this, [](bool success, const QString &msg){
        if (success) {
            qDebug() << "Login succeeded:" << msg;
        } else {
            qDebug() << "Login failed:" << msg;
        }
    });
}

QString Controller::username() const
{
    return m_username;
}

void Controller::setUsername(const QString &username)
{
    if (m_username != username) {
        m_username = username;
        emit usernameChanged();
    }
}

QString Controller::password() const
{
    return m_password;
}

void Controller::setPassword(const QString &password)
{
    if (m_password != password) {
        m_password = password;
        emit passwordChanged();
    }
}

void Controller::onLoginClicked()
{
    if (m_username.isEmpty() || m_password.isEmpty()) {
        emit loginResult(false, "Username or password cannot be empty.");
        return;
    }
    // 模拟异步登录
    QTimer::singleShot(1000, this, &Controller::simulateLogin);
}

void Controller::onLogoutClicked()
{
    qDebug() << "Logging out...";
    emit logoutDone();
}

void Controller::onDataRequested(const QString &requestId)
{
    // 模拟异步数据获取
    QTimer::singleShot(500, this, [this, requestId]() {
        simulateDataFetch(requestId);
    });
}

void Controller::simulateLogin()
{
    // 模拟后端验证
    bool success = (m_username == "admin" && m_password == "123456");
    QString msg = success ? "Welcome!" : "Invalid credentials.";
    emit loginResult(success, msg);
}

void Controller::simulateDataFetch(const QString &requestId)
{
    // 模拟返回数据
    QVariantMap data;
    data["id"] = requestId;
    data["value"] = 42;
    emit dataReceived(requestId, QVariant(data));
}
