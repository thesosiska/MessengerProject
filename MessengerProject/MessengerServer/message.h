#ifndef MESSAGE_H
#define MESSAGE_H

#include <QString>
#include <QDateTime>

struct Message {
    QString sender;
    QString receiver;
    QString text;
    QDateTime timestamp;
};

#endif