#include "chatserver.h"
#include"serverworker.h"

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
    // 把每个客户端 worker 的日志转发到服务器界面
    connect(worker, &ServerWorker::logMessage, this, &ChatServer::logMessage);
    m_clients.append(worker);
    emit logMessage(QString("新的用户连接成功：%1:%2")
                    .arg(worker->peerAddress())
                    .arg(worker->peerPort()));
}

void ChatServer::stopServer()
{
    close();
}
