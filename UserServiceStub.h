#ifndef USERSERVICESTUB_H
#define USERSERVICESTUB_H

#include "IUserService.h"
#include <QString>

class UserServiceStub : public IUserService
{
public:
    bool authenticate(const QString &username, const QString &password) override
    {
        // Placeholder: accept 'admin'/'admin'
        return username == "admin" && password == "admin";
    }

    void logout() override
    {
        // No-op for stub
    }
};

#endif // USERSERVICESTUB_H
