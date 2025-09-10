#include "networkthread.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

bool wifihttp = true;

NetworkThread::NetworkThread(qintptr ID, QObject *parent )
{
    this->socketDescriptor =ID;
    connect(&Timer, SIGNAL(timeout()), this, SLOT(TimerEvent()));
    Timer.start(1000);
}


void NetworkThread::readyRead()
{
    QByteArray Data = socket->readAll();
    qDebug() << socketDescriptor <<  " Date in:" + Data;
    if (wifihttp)
    {
        QString content;
        content = "<h1>Hellow world</h1>";
/*
         content += "<script>";
         content +=  "function autoRefresh() {" ;
         content +=  "           window.location = window.location.href;";
         content += "       }";
         content +="       setInterval('autoRefresh()', 2000);";
         content +="   </script>";
*/
        const auto encoded = content.toUtf8();
        QString response = "HTTP/1.1 200 OK\r\n\r\n%1";
        socket->write("<meta http-equiv=\"refresh\" content=\"1\">");
        socket->write(response.arg(QTime::currentTime().toString()).toUtf8());
        socket->write("E2 sensor reading from http server......%");
        socket->write("\r\n");
        socket->write(encoded);

        socket->disconnectFromHost();

    }
    else
    {
        emit newDataRecieved(Data);
    }
}


void NetworkThread::SendResponse(QByteArray strResponse)
{
    socket->write(strResponse);
 //   socket->write(strResponse);
 //   socket->write("strResponse");
    qDebug()<<"send out: " << strResponse;
}

void NetworkThread::TimerEvent()
{
    readyRead();
    qDebug()<<"TimerEvent: ";
}


void NetworkThread::disconnected()
{
    qDebug() << socketDescriptor <<"Disconnected.";
    socket -> deleteLater();
    exit(0);
}

void NetworkThread::run(){
    qDebug()<<"Thread starting";
    socket = new QTcpSocket();
    if(!socket->setSocketDescriptor(this->socketDescriptor)){
        qDebug()<< socket->error() << "socket->error().";
        emit error(socket->error());
        return;
    }

    connect(socket,SIGNAL (readyRead()), this, SLOT(readyRead()), Qt::DirectConnection);
    connect (socket,SIGNAL(disconnect()),this, SLOT(disconnect()));

    qDebug()<< socketDescriptor << "Client Connected.";
    exec();
}

