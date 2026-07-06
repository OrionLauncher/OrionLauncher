#include "Controller.hpp"
#include <QDebug>

// 模拟后端服务类（实际使用时应包含真实服务）
class Controller::BackendService {
public:
    bool launchApp(const QString &appId) {
        // 模拟启动逻辑
        qDebug() << "Launching app:" << appId;
        return true;
    }

    QList<QString> searchApps(const QString &query) {
        // 模拟搜索逻辑
        return {"App1", "App2", "App3"};
    }
};

Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_service(new BackendService())
{
}

Controller::~Controller()
{
    delete m_service;
}

void Controller::onLaunch(const QString &appId)
{
    if (appId.isEmpty()) {
        emit launchResult(appId, false);
        emit statusMessage("Invalid app ID");
        return;
    }

    bool success = m_service->launchApp(appId);
    emit launchResult(appId, success);
    if (success) {
        emit statusMessage("Launched " + appId);
    } else {
        emit statusMessage("Failed to launch " + appId);
    }
}

void Controller::onSearch(const QString &query)
{
    if (query.isEmpty()) {
        emit searchResult({});
        return;
    }

    QList<QString> results = m_service->searchApps(query);
    emit searchResult(results);
    emit statusMessage("Search completed for: " + query);
}

void Controller::onSettingsChanged(const QString &key, const QVariant &value)
{
    // 处理设置变更逻辑
    emit statusMessage("Setting " + key + " changed to " + value.toString());
}
