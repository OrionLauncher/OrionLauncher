#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QString>

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

signals:
    // Signals emitted to update UI
    void dataReady(const QString &jsonData);
    void errorOccurred(const QString &errorMessage);
    void progressUpdated(int percent);

public slots:
    // Slots to handle UI actions
    void onStartProcess(const QString &params);
    void onStopProcess();
    void onSettingsChanged(const QString &key, const QString &value);

private:
    void processData(const QString &params);
    void sendRequest();
    void handleResponse(const QString &response);

    bool m_isRunning;
    QString m_currentParams;
};

#endif // CONTROLLER_H
