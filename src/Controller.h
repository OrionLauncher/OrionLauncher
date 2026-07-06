#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);

signals:
    void updateUI(const QString &data);
    void requestData();

public slots:
    void onActionTriggered();
    void onDataReceived(const QString &data);

private:
    QString m_data;
};

#endif // CONTROLLER_H
