#include "tcpserver.h"

TCPServer::TCPServer(QObject *parent) : QTcpServer(parent)
{

}


void TCPServer::startServer()
{
    int port =1234;

    if(!this->listen(QHostAddress::Any,port))
    {
        qDebug()<< "Could not start a server.";
    }
    else
    {
        qDebug()<< "Listening to port" << port << ".....";
    }
}


void TCPServer::incomingConnection(qintptr socketDescriptor)
{
    qDebug() << socketDescriptor << "Connecting....";

    NetworkThread *thread = new NetworkThread(socketDescriptor,this);
    connect(thread,SIGNAL(finished()),thread,SLOT(deleteLater()));
//    connect(thread,SIGNAL(newDataRecieved(QByteArray)),this,SIGNAL(newDataRecieved(QByteArray)));
    connect(thread,SIGNAL(newDataRecieved(QByteArray)),this,SLOT(testslot(QByteArray)));
    connect(this,SIGNAL(SendResponse(QByteArray)),thread,SLOT(SendResponse(QByteArray)));
    thread ->start();
}


void TCPServer::testslot(QByteArray qarray)
{
    emit newDataRecieved(qarray);
    qDebug()<<"testslot.........";
}
