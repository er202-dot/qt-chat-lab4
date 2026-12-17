#include "clientworker.h"
#include <QDataStream>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

ClientWorker::ClientWorker(QObject *parent)
    : QObject{parent}
{
    m_clientSocket = new QTcpSocket(this);
    connect(m_clientSocket, &QTcpSocket::readyRead,
            this, &ClientWorker::onReadyRead);
    connect(m_clientSocket, &QTcpSocket::connected,
            this, &ClientWorker::onConnected);
    connect(m_clientSocket, &QTcpSocket::disconnected,
            this, &ClientWorker::onDisconnected);
    connect(m_clientSocket, &QAbstractSocket::errorOccurred,
            this, &ClientWorker::onError);
}

void ClientWorker::connectToHost(const QString &host, quint16 port)
{
    m_clientSocket->connectToHost(host, port);
}

void ClientWorker::disconnectFromHost()
{
    if (m_clientSocket->state() != QAbstractSocket::UnconnectedState)
        m_clientSocket->disconnectFromHost();
}

bool ClientWorker::isConnected() const
{
    return m_clientSocket->state() == QAbstractSocket::ConnectedState;
}

void ClientWorker::setUserName(const QString &name)
{
    m_userName = name;
}

void ClientWorker::sendMessage(const QString &text, const QString &type)
{
    if (text.isEmpty())
        return;

    QJsonObject message;
    message["type"] = type;
    message["sender"] = m_userName;
    message["text"] = text;
    sendJson(message);
}

void ClientWorker::sendJson(const QJsonObject &message)
{
    if (m_clientSocket->state() != QAbstractSocket::ConnectedState)
        return;

    QDataStream clientStream(m_clientSocket);
    clientStream.setVersion(QDataStream::Qt_6_11);
    clientStream << QJsonDocument(message).toJson();
}

void ClientWorker::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_clientSocket);
    socketStream.setVersion(QDataStream::Qt_6_11);

    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;
        if (socketStream.commitTransaction()) {
            // 解析 JSON
            QJsonParseError err;
            QJsonDocument doc = QJsonDocument::fromJson(jsonData, &err);
            if (err.error == QJsonParseError::NoError && doc.isObject()) {
                const QJsonObject obj = doc.object();
                const QString type = obj.value("type").toString();
                if (type == "userlist") {
                    // 用户列表：服务器下发 {"type":"userlist","userlist":["a","b"]}
                    QStringList users;
                    const QJsonArray userArray = obj.value("userlist").toArray();
                    for (const QJsonValue &value : userArray)
                        users.append(value.toString());
                    emit userListReceived(users);
                } else {
                    // 聊天消息：{"type":"message","sender":"张三","text":"你好"}
                    emit receivedMessage(obj.value("sender").toString(),
                                         obj.value("text").toString());
                }
            }
        } else {
            break;
        }
    }
}

void ClientWorker::onConnected()
{
    // 连上服务器后先发 login，服务器据此记录昵称并下发用户列表
    QJsonObject login;
    login["type"] = "login";
    login["username"] = m_userName;
    sendJson(login);

    emit connected();
}

void ClientWorker::onDisconnected()
{
    emit disconnected();
}

void ClientWorker::onError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    emit errorOccurred(m_clientSocket->errorString());
}
