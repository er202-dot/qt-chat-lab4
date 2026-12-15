#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include<QTcpServer>
#include<QTcpSocket>

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(QObject *parent = nullptr);
    virtual bool setSocketDescriptor(qintptr socketDescriptor);
private:
    QTcpSocket *m_serverSocket;

signals:
    void logMessage(const QString &msg);

public slots:
    void onReadyRead();
    void sendMessage(const QString &text,const QString &type="message");
};

#endif // SERVERWORKER_H
