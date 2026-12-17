#include "serverworker.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
{
    m_serverSocket=new QTcpSocket(this);
    connect(m_serverSocket,&QTcpSocket::readyRead,this,&ServerWorker::onReadyRead);
    connect(m_serverSocket,&QTcpSocket::disconnected,this,&ServerWorker::disconnectedFromClient);
}

bool ServerWorker::setSocketDescriptor(qintptr socketDescriptor)
{
    return m_serverSocket->setSocketDescriptor(socketDescriptor);
}

QString ServerWorker::peerAddress() const
{
    return m_serverSocket->peerAddress().toString();
}

quint16 ServerWorker::peerPort() const
{
    return m_serverSocket->peerPort();
}

void ServerWorker::setUserName(const QString &name)
{
    m_userName = name;
}

QString ServerWorker::userName() const
{
    return m_userName;
}

bool ServerWorker::isLoggedIn() const
{
    return !m_userName.isEmpty();
}

void ServerWorker::disconnectClient()
{
    if (m_serverSocket->state() != QAbstractSocket::UnconnectedState)
        m_serverSocket->disconnectFromHost();
}

void ServerWorker::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_6_11);
    // 循环读取，一次 readyRead 可能包含多条完整消息
    for (;;){
        socketStream.startTransaction();
        socketStream >> jsonData;
        if (!socketStream.commitTransaction())
            break;

        // 解析 JSON
        QJsonParseError parseError;
        const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            emit logMessage("JSON 解析失败：" + parseError.errorString());
            continue;
        }
        if (!jsonDoc.isObject()) {
            emit logMessage("收到的数据不是 JSON 对象");
            continue;
        }

        // 交给 ChatServer 统一处理（登录 / 消息广播）
        emit jsonReceived(jsonDoc.object());
    }
}

void ServerWorker::sendJson(const QJsonObject &message)
{
    if (m_serverSocket->state() != QAbstractSocket::ConnectedState)
        return;

    QDataStream serverStream(m_serverSocket);
    serverStream.setVersion(QDataStream::Qt_6_11);
    serverStream << QJsonDocument(message).toJson();
}
