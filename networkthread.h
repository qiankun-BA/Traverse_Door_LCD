#ifndef NETWORKTHREAD_H
#define NETWORKTHREAD_H

#include <QObject>
#include <QThread>
#include <QtNetwork>
#include <QTcpSocket>
#include <QDebug>
#include <QTimer>

class NetworkThread : public QThread
{
    Q_OBJECT
public:
    NetworkThread(qintptr ID, QObject *parent = 0);
    void run() ;

private:
    QTcpSocket *socket;
    qintptr socketDescriptor;
    QTimer Timer;
public slots:
    void readyRead();
    void disconnected();
    void SendResponse(QByteArray strResponse);
signals:
    void error(QTcpSocket::SocketError socketerror);
    void newDataRecieved(QByteArray);

 private slots:
       void TimerEvent();
};

#endif // NETWORKTHREAD_H
