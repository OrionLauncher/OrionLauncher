#ifndef IUSERSERVICE_H
#define IUSERSERVICE_H

#include <QString>

class IUserService
{
public:
    virtual ~IUserService() = default;
    virtual bool authenticate(const QString &username, const QString &password) = 0;
    virtual void logout() = 0;
};

#endif // IUSERSERVICE_H
