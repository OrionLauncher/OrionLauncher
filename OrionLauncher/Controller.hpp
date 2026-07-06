#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <QObject>
#include <QString>

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

    // 槽函数：处理前端请求
public slots:
    void onLaunch(const QString &appId);
    void onSearch(const QString &query);
    void onSettingsChanged(const QString &key, const QVariant &value);

    // 信号：通知前端更新
signals:
    void launchResult(const QString &appId, bool success);
    void searchResult(const QList<QString> &results);
    void statusMessage(const QString &message);

private:
    // 后端服务接口（示例）
    class BackendService;
    BackendService *m_service;
};

#endif // CONTROLLER_HPP
