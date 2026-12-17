#include "clientworker.h"
#include <QDataStream>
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
    if (m_clientSocket->state() != QAbstractSocket::ConnectedState)
        return;

    if (!text.isEmpty()) {
        QDataStream clientStream(m_clientSocket);
        clientStream.setVersion(QDataStream::Qt_6_11);

        QJsonObject message;
        message["type"] = type;
        message["sender"] = m_userName;
        message["text"] = text;

        clientStream << QJsonDocument(message).toJson();
    }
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
                QJsonObject obj = doc.object();
                QString type = obj.value("type").toString();
                QString text = obj.value("text").toString();
                emit receivedMessage(text, type);
            }
        } else {
            break;
        }
    }
}

void ClientWorker::onConnected()
{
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
