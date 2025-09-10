#ifndef WEBSERVER_H
#define WEBSERVER_H

#include <QObject>
#include <memory>

class QTcpServer;

        
class Webserver : public QObject
{
    Q_OBJECT
public:
    explicit Webserver(QObject *parent = nullptr);
    ~Webserver() override;
    
    void start();

private:
    const std::unique_ptr<QTcpServer> m_server;

private slots:
    void newConnection();
    
signals:

};

#endif // WEBSERVER_H
