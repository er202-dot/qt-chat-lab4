#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_client(new ClientWorker(this))
{
    ui->setupUi(this);

    // 初始显示登录页
    ui->stackedWidget->setCurrentWidget(ui->loginPage);

    // 预填默认值，方便调试
    ui->serverAddressEdit->setText("127.0.0.1");
    ui->usernameEdit->setText("客户端");

    // 连接 ClientWorker 的信号槽
    connect(m_client, &ClientWorker::connected,
            this, &MainWindow::onConnected);
    connect(m_client, &ClientWorker::disconnected,
            this, &MainWindow::onDisconnected);
    connect(m_client, &ClientWorker::receivedMessage,
            this, &MainWindow::onReceivedMessage);
    connect(m_client, &ClientWorker::userListReceived,
            this, &MainWindow::onUserListReceived);
    connect(m_client, &ClientWorker::errorOccurred,
            this, &MainWindow::onErrorOccurred);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked()
{
    QString host = ui->serverAddressEdit->text().trimmed();
    QString userName = ui->usernameEdit->text().trimmed();

    if (host.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入服务器地址");
        return;
    }
    if (userName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入昵称");
        return;
    }

    // 记住昵称，随每条消息一起发送给服务器
    m_client->setUserName(userName);

    // 连接服务器（端口与服务器端保持一致：1967）
    m_client->connectToHost(host, 1967);
}

void MainWindow::on_sendButton_clicked()
{
    QString msg = ui->saylineEdit->text();
    if (msg.isEmpty())
        return;
    if (!m_client->isConnected()) {
        ui->roomtextEdit->append("尚未连接到服务器");
        return;
    }

    // 只发送消息正文，昵称由 ClientWorker 单独放在 sender 字段里
    m_client->sendMessage(msg);

    // 清空输入框
    ui->saylineEdit->clear();
}

void MainWindow::on_loginoutButton_clicked()
{
    // 断开连接
    m_client->disconnectFromHost();
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    ui->roomtextEdit->clear();
    ui->userlistWidget->clear();
}

void MainWindow::onConnected()
{
    // 新会话从干净状态开始，旧聊天记录和用户列表不再保留
    ui->roomtextEdit->clear();
    ui->userlistWidget->clear();
    ui->roomtextEdit->append("成功连接到服务器");
    // 用户列表由服务器下发 userlist 后自动填充
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
}

void MainWindow::onDisconnected()
{
    ui->userlistWidget->clear();
    ui->roomtextEdit->clear();

    // 主动点"退出"时已经切回登录页；只有异常掉线才提示并切页
    if (ui->stackedWidget->currentWidget() == ui->chatPage) {
        QMessageBox::information(this, "提示", "与服务器的连接已断开");
        ui->stackedWidget->setCurrentWidget(ui->loginPage);
    }
}

void MainWindow::onReceivedMessage(const QString &sender, const QString &text)
{
    // 有发送者就显示 "昵称：内容"，服务器系统消息则原样显示
    if (sender.isEmpty())
        ui->roomtextEdit->append(text);
    else
        ui->roomtextEdit->append(sender + "：" + text);
}

void MainWindow::onUserListReceived(const QStringList &users)
{
    // 整表刷新在线用户列表
    ui->userlistWidget->clear();
    ui->userlistWidget->addItems(users);
}

void MainWindow::onErrorOccurred(const QString &err)
{
    QMessageBox::critical(this, "网络错误", err);
}
