#include "serverworker.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
{
    m_serverSocket=new QTcpSocket(this);
    connect(m_serverSocket,&QTcpSocket::readyRead,this,&ServerWorker::onReadyRead);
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

        // 取出 sender / type / text 字段
        const QJsonObject message = jsonDoc.object();
        const QString type = message.value("type").toString();
        const QString text = message.value("text").toString();
        QString sender = message.value("sender").toString();
        if (sender.isEmpty())
            sender = "未知用户";
        if (type == "message")
            emit logMessage(QString("用户 %1 发送消息：%2").arg(sender, text));
        else
            emit logMessage(QString("用户 %1 发送[%2]：%3").arg(sender, type, text));

        sendMessage("I received message");
    }
}

void ServerWorker::sendMessage(const QString &text, const QString &type)
{
    if (m_serverSocket->state() != QAbstractSocket::ConnectedState)
        return;

    if (!text.isEmpty()) {
        // create a QDataStream operating on the socket
        QDataStream serverStream(m_serverSocket);
        serverStream.setVersion(QDataStream::Qt_6_11);

     // Create the JSON we want to send
        QJsonObject message;
        message["type"] = type;
        message["text"] = text;

        // send the JSoN using QDataStream
        serverStream << QJsonDocument (message).toJson();
    }
}
