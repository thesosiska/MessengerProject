#include "server.h"

#include <QDateTime>
#include <QHostAddress>

Server::Server(QObject *parent)
    : QTcpServer(parent)
{
}

void Server::incomingConnection(qintptr socketDescriptor)
{
    QTcpSocket *socket = new QTcpSocket(this);
    socket->setSocketDescriptor(socketDescriptor);
    sockets.append(socket);

    connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
        QString data = QString::fromUtf8(socket->readAll()).trimmed();
        QStringList parts = data.split("|");

        if (parts.size() < 3) return;

        QString username = parts[0];

        for (const User &u : users) {
            if (u.username == username && u.isBanned) {
                socket->write("SYSTEM|YOU|You are banned");
                socket->flush();
                socket->disconnectFromHost();
                return;
            }
        }

        bool exists = false;

        for (User &u : users) {
            if (u.username == username) {
                exists = true;
                u.isOnline = true;
                break;
            }
        }

        if (!exists) {
            User u;
            u.username = username;
            u.ip = socket->peerAddress().toString();
            u.isOnline = true;
            u.isBanned = false;

            users.append(u);
        }

        socket->setProperty("username", username);
        emit userListUpdated();

        Message msg;
        msg.sender = parts[0];
        msg.receiver = parts[1];
        msg.text = parts[2];
        msg.timestamp = QDateTime::currentDateTime();

        messages.append(msg);
        emit messageReceived(msg);

        QString sendData = msg.sender + "|" + msg.receiver + "|" + msg.text;

        for (QTcpSocket *s : sockets) {
            if (s->state() == QAbstractSocket::ConnectedState) {
                s->write(sendData.toUtf8());
                s->flush();
            }
        }
    });

    connect(socket, &QTcpSocket::disconnected, this, [this, socket]() {
        QString username = socket->property("username").toString();

        for (User &u : users) {
            if (u.username == username) {
                u.isOnline = false;
            }
        }

        sockets.removeAll(socket);
        socket->deleteLater();

        emit userListUpdated();
    });
}

QList<User> Server::getUsers() const
{
    return users;
}

QList<Message> Server::getMessages() const
{
    return messages;
}

void Server::kickUser(const QString &username)
{
    for (QTcpSocket *socket : sockets) {
        if (socket->property("username").toString() == username) {
            socket->write("SYSTEM|YOU|You were kicked");
            socket->flush();
            socket->disconnectFromHost();
        }
    }
}

void Server::banUser(const QString &username)
{
    for (User &u : users) {
        if (u.username == username) {
            u.isBanned = true;
        }
    }

    kickUser(username);
    emit userListUpdated();
}

void Server::unbanUser(const QString &username)
{
    for (User &u : users) {
        if (u.username == username) {
            u.isBanned = false;
        }
    }

    emit userListUpdated();
}