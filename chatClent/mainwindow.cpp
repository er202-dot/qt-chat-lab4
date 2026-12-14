#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked()//登录聊天室按钮
{
ui->stackedWidget->setCurrentWidget(ui->chatPage);
}



void MainWindow::on_sendButton_clicked()//聊天室发送按钮
{

}


void MainWindow::on_loginoutButton_clicked()//聊天室退出按钮
{
  ui->stackedWidget->setCurrentWidget(ui->loginPage);
}

