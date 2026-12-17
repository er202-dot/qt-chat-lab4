#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "clientworker.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_loginButton_clicked();      // 登录聊天室按钮
    void on_sendButton_clicked();       // 聊天室发送按钮
    void on_loginoutButton_clicked();   // 聊天室退出按钮

    // ClientWorker 相关槽
    void onConnected();
    void onDisconnected();
    void onReceivedMessage(const QString &sender, const QString &text);
    void onUserListReceived(const QStringList &users);
    void onErrorOccurred(const QString &err);

private:
    Ui::MainWindow *ui;
    ClientWorker *m_client;
};
#endif // MAINWINDOW_H
