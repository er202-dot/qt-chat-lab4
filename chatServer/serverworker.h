#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(QObject *parent = nullptr);
    virtual bool setSocketDescriptor(qintptr socketDescriptor);

    // 对端地址和端口，用于在日志中标识是哪个客户端
    QString peerAddress() const;
    quint16 peerPort() const;
    // 登录用户名（昵称）
    void setUserName(const QString &name);
    QString userName() const;
    bool isLoggedIn() const;
    // 主动断开该客户端（服务器停止时使用）
    void disconnectClient();

private:
    QTcpSocket *m_serverSocket;
    QString m_userName;

signals:
    void logMessage(const QString &msg);
    // 收到一包完整的 JSON 数据
    void jsonReceived(const QJsonObject &doc);
    // 客户端断开连接
    void disconnectedFromClient();

public slots:
    void onReadyRead();
    // 向该客户端发送一条 JSON 消息
    void sendJson(const QJsonObject &message);
};

#endif // SERVERWORKER_H
