#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "server.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateUsers();
    void updateMessages(Message msg);

    void on_kickButton_clicked();
    void on_banButton_clicked();
    void on_unbanButton_clicked();

private:
    Ui::MainWindow *ui;
    Server *server;
};

#endif