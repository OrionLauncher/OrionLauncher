#include "controller.h"
#include <QThread>
#include <QDebug>

Controller::Controller(QObject *parent)
    : QObject(parent)
{
}

Controller::~Controller()
{
}

void Controller::onLaunchClicked()
{
    emit launchStarted();
    emit statusUpdated("正在启动...");
    // 模拟耗时操作
    QThread::msleep(2000);
    // 假设启动成功
    bool success = true;
    QString message = success ? "启动成功" : "启动失败";
    emit launchFinished(success, message);
    emit statusUpdated(message);
}

void Controller::onSettingsClicked()
{
    emit statusUpdated("打开设置...");
    // 实际项目将打开设置窗口
}

void Controller::performLaunch()
{
    // 实际执行启动逻辑
}
