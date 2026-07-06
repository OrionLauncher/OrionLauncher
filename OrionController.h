#ifndef ORIONCONTROLLER_H
#define ORIONCONTROLLER_H

#include <QObject>
#include <QString>
#include <QVariantMap>

class OrionController : public QObject
{
    Q_OBJECT

public:
    explicit OrionController(QObject *parent = nullptr);
    ~OrionController();

signals:
    // 通知前端状态变化
    void statusChanged(const QString &status);
    void processStarted();
    void processStopped();
    void errorOccurred(const QString &errorMessage);

public slots:
    // 前端调用的接口
    void startProcess(const QVariantMap &params);
    void stopProcess();
    void handleFrontendRequest(const QString &action, const QVariantMap &data);

private:
    bool isRunning;
    void emitStatus(const QString &status);
};

#endif // ORIONCONTROLLER_H
