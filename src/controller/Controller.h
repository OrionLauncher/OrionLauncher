#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>

class Backend;
class MainWindow;

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();

    void setBackend(Backend *backend);
    void setMainWindow(MainWindow *mainWindow);

signals:
    void updateProgress(int value);
    void operationFinished(bool success);

public slots:
    void handleStartButtonClicked();
    void handleCancelButtonClicked();

private slots:
    void onProgressUpdated(int progress);
    void onOperationFinished(bool success);

private:
    Backend *m_backend;
    MainWindow *m_mainWindow;
};

#endif // CONTROLLER_H
