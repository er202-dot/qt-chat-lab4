#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QJsonObject>
#include "serverworker.h"

class ChatServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent=nullptr);
protected:
    void incomingConnection(qintptr socketDescriptor) override;
private:
    // 把 JSON 消息发给所有已登录客户端
    void broadcast(const QJsonObject &message);
    // 整理在线用户列表并下发
    void broadcastUserList();

    QVector<ServerWorker*>m_clients;
signals:
    void logMessage(const QString &msg);
public slots:
    void stopServer();
private slots:
    void onJsonReceived(ServerWorker *sender, const QJsonObject &doc);
    void onUserDisconnected(ServerWorker *worker);
};

#endif // CHATSERVER_H
