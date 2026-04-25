#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    socket = new QTcpSocket(this);

    connect(socket, &QTcpSocket::readyRead, this, &MainWindow::readMessage);

    ui->statusbar->showMessage("Not connected");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_connectButton_clicked()
{
    socket->connectToHost("127.0.0.1", 1234);

    if (socket->waitForConnected(3000)) {
        ui->statusbar->showMessage("Connected to server");
    } else {
        ui->statusbar->showMessage("Connection failed");
    }
}

void MainWindow::on_sendButton_clicked()
{
    QString username = ui->usernameEdit->text();
    QString receiver = ui->receiverEdit->text();
    QString text = ui->messageEdit->text();

    if (username.isEmpty() || text.isEmpty()) {
        return;
    }

    if (receiver.isEmpty()) {
        receiver = "ALL";
    }

    QString data = username + "|" + receiver + "|" + text;

    socket->write(data.toUtf8());
    socket->flush();

    ui->messageEdit->clear();
}

void MainWindow::readMessage()
{
    QString data = QString::fromUtf8(socket->readAll()).trimmed();
    QStringList parts = data.split("|");

    if (parts.size() < 3) return;

    QString sender = parts[0];
    QString receiver = parts[1];
    QString text = parts[2];

    ui->chatListWidget->addItem(sender + " -> " + receiver + ": " + text);
}