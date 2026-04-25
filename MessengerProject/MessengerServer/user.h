#ifndef USER_H
#define USER_H

#include <QString>

struct User {
    QString username;
    QString ip;
    bool isOnline;
    bool isBanned;
};

#endif