#ifndef CLIENTWORKER_H
#define CLIENTWORKER_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>
#include <QStringList>

class ClientWorker : public QObject
{
    Q_OBJECT
public:
    explicit ClientWorker(QObject *parent = nullptr);

    // 连接到服务器
    void connectToHost(const QString &host, quint16 port);
    // 断开连接
    void disconnectFromHost();
    // 当前连接状态
    bool isConnected() const;
    // 设置当前客户端昵称（发送消息时一并带上，供服务器识别发送者）
    void setUserName(const QString &name);

signals:
    // 收到聊天消息（sender 为发送者昵称，text 为消息正文）
    void receivedMessage(const QString &sender, const QString &text);
    // 收到服务器下发的在线用户列表
    void userListReceived(const QStringList &users);
    // 连接成功
    void connected();
    // 断开连接
    void disconnected();
    // 错误信息
    void errorOccurred(const QString &err);

public slots:
    // 向服务器发送消息（JSON 格式：type + sender + text）
    void sendMessage(const QString &text, const QString &type = "message");

private slots:
    void onReadyRead();
    void onConnected();
    void onDisconnected();
    void onError(QAbstractSocket::SocketError socketError);

private:
    // 把 JSON 对象通过 socket 发给服务器
    void sendJson(const QJsonObject &message);

    QTcpSocket *m_clientSocket;
    QString m_userName;
};

#endif // CLIENTWORKER_H
