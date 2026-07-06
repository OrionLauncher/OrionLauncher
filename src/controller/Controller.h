#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);

signals:
    void requestData();
    void dataReceived(const QByteArray &data);
    void errorOccurred(const QString &error);

public slots:
    void onUserAction();
    void onDataProcessed(const QString &result);

private:
    void connectSignals();
};

#endif // CONTROLLER_H
