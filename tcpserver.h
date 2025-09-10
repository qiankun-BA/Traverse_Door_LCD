#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QObject>
#include <QDebug>
#include "networkthread.h"

class TCPServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit TCPServer(QObject *parent =0);
    void startServer();
protected:
    void incomingConnection(qintptr socketDescriptor);

signals:
    void newDataRecieved(QByteArray);
    void SendResponse(QByteArray strResponse);
private slots:
    void testslot(QByteArray);

};

#endif // TCPSERVER_H
