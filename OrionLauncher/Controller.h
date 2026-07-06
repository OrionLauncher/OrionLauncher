#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include "View.h"
#include "Backend.h"

class Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(View *view, Backend *backend, QObject *parent = nullptr);
    ~Controller();

private:
    View *m_view;
    Backend *m_backend;

private slots:
    void onLoginClicked(const QString &username, const QString &password);
    void onLogoutClicked();
    void onBackendLoginResult(bool success);
    void onBackendDataUpdated(const QVariantMap &data);
};

#endif // CONTROLLER_H
