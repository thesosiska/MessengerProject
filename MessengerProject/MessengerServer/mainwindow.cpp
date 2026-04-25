#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHostAddress>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    server = new Server(this);

    if (!server->listen(QHostAddress::Any, 1234)) {
        ui->statusbar->showMessage("Server error: " + server->errorString());
    } else {
        ui->statusbar->showMessage("Server started on port 1234");
    }

    connect(server, &Server::userListUpdated, this, &MainWindow::updateUsers);
    connect(server, &Server::messageReceived, this, &MainWindow::updateMessages);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateUsers()
{
    ui->userListWidget->clear();

    for (const User &u : server->getUsers()) {
        QString text = u.username;

        if (u.isBanned) {
            text += " [BANNED]";
        } else if (u.isOnline) {
            text += " [ONLINE]";
        } else {
            text += " [OFFLINE]";
        }

        ui->userListWidget->addItem(text);
    }
}

void MainWindow::updateMessages(Message msg)
{
    QString line = QString("[%1] %2 -> %3: %4")
    .arg(msg.timestamp.toString("hh:mm:ss"))
        .arg(msg.sender)
        .arg(msg.receiver)
        .arg(msg.text);

    ui->messageListWidget->addItem(line);
}

void MainWindow::on_kickButton_clicked()
{
    if (!ui->userListWidget->currentItem()) return;

    QString username = ui->userListWidget->currentItem()->text().split(" ").first();
    server->kickUser(username);
}

void MainWindow::on_banButton_clicked()
{
    if (!ui->userListWidget->currentItem()) return;

    QString username = ui->userListWidget->currentItem()->text().split(" ").first();
    server->banUser(username);
}

void MainWindow::on_unbanButton_clicked()
{
    if (!ui->userListWidget->currentItem()) return;

    QString username = ui->userListWidget->currentItem()->text().split(" ").first();
    server->unbanUser(username);
}