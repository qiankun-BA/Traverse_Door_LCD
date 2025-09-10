#include "webserver.h"

#include <QTcpServer>
#include <QDebug>

Webserver::Webserver(QObject *parent) : 
    QObject(parent),
    m_server(std::make_unique<QTcpServer>())
{
    connect(m_server.get(),&QTcpServer::newConnection,this,&Webserver::newConnection);
}

void Webserver::start()
{
    m_server->listen(QHostAddress::Any,8080);
}

Webserver::~Webserver() = default;

void Webserver::newConnection()
{
    qDebug()<<"new Connection()";
}
