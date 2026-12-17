#include "chatserver.h"
#include"serverworker.h"
#include <QJsonArray>

ChatServer::ChatServer(QObject *parent):
    QTcpServer(parent)
{

}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    ServerWorker *worker=new ServerWorker(this);
    if(!worker->setSocketDescriptor(socketDescriptor)){
        worker->deleteLater();
        return;
    }
    // 把每个客户端 worker 的日志、JSON 消息、断开事件交给 ChatServer 处理
    connect(worker, &ServerWorker::logMessage, this, &ChatServer::logMessage);
    connect(worker, &ServerWorker::jsonReceived, this,
            [this, worker](const QJsonObject &doc){ onJsonReceived(worker, doc); });
    connect(worker, &ServerWorker::disconnectedFromClient, this,
            [this, worker]{ onUserDisconnected(worker); });

    m_clients.append(worker);
    emit logMessage(QString("新的用户连接成功：%1:%2")
                    .arg(worker->peerAddress())
                    .arg(worker->peerPort()));
}

void ChatServer::onJsonReceived(ServerWorker *sender, const QJsonObject &doc)
{
    const QString type = doc.value("type").toString();

    // 未登录的客户端只允许发送 login
    if (!sender->isLoggedIn()) {
        if (type != "login") {
            emit logMessage(QString("来自 %1:%2 的消息未登录，已忽略")
                            .arg(sender->peerAddress())
                            .arg(sender->peerPort()));
            return;
        }
        const QString name = doc.value("username").toString().simplified();
        if (name.isEmpty()) {
            emit logMessage("登录失败：昵称为空");
            return;
        }
        sender->setUserName(name);
        emit logMessage(QString("用户 %1 登录成功（%2:%3）")
                        .arg(name, sender->peerAddress())
                        .arg(sender->peerPort()));
        // 登录后立即把最新用户列表发给所有客户端
        broadcastUserList();
        return;
    }

    if (type == "message") {
        const QString text = doc.value("text").toString();
        emit logMessage(QString("用户 %1 发送消息：%2")
                        .arg(sender->userName(), text));
        // 广播给所有已登录客户端（包括发送者自己）
        broadcast(doc);
    }
}

void ChatServer::broadcast(const QJsonObject &message)
{
    for (ServerWorker *worker : m_clients) {
        if (!worker->isLoggedIn())
            continue;
        worker->sendJson(message);
    }
}

void ChatServer::broadcastUserList()
{
    QJsonArray userArray;
    for (ServerWorker *worker : m_clients) {
        if (worker->isLoggedIn())
            userArray.append(worker->userName());
    }

    QJsonObject message;
    message["type"] = "userlist";
    message["userlist"] = userArray;
    broadcast(message);
}

void ChatServer::onUserDisconnected(ServerWorker *worker)
{
    const QString name = worker->userName();
    m_clients.removeAll(worker);
    worker->deleteLater();

    if (!name.isEmpty()) {
        emit logMessage(QString("用户 %1 已离开聊天室").arg(name));
        // 有人离开，重新下发用户列表
        broadcastUserList();
    }
}

void ChatServer::stopServer()
{
    close();

    // 停止服务器时断开所有客户端连接并清理用户表
    const QVector<ServerWorker*> clients = m_clients;
    m_clients.clear();
    for (ServerWorker *worker : clients) {
        // 先断开信号，避免断开过程中再次触发 onUserDisconnected
        disconnect(worker, nullptr, this, nullptr);
        worker->disconnectClient();
        worker->deleteLater();
    }
}
