#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QList>

#include "user.h"
#include "message.h"

class Server : public QTcpServer
{
    Q_OBJECT

public:
    explicit Server(QObject *parent = nullptr);

    QList<User> getUsers() const;
    QList<Message> getMessages() const;

    void kickUser(const QString &username);
    void banUser(const QString &username);
    void unbanUser(const QString &username);

signals:
    void userListUpdated();
    void messageReceived(Message msg);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private:
    QList<User> users;
    QList<Message> messages;
    QList<QTcpSocket*> sockets;
};

#endif