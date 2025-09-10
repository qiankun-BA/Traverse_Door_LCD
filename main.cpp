#include "mainwindow.h"
#include "General.h"
#include <QFile>
#include <QApplication>
#include <QDebug>
#include <QSplashScreen>
#include <QTimer>
//#include "tcpserver.h"
#//include "networkthread.h"
//#include <QTranslator>
#include <QSettings>
#include "inc/global.h"
#include <QGuiApplication>
#include <cstring>
//#include <qqrencode.h>
//#include <libqtqrencode_global.h>
//version1.02 : 09/10/2025
/**
 * @brief handleVisibleChanged. Set the Virtualkeyboard
 */
static void handleVisibleChanged(){
    if (!QGuiApplication::inputMethod()->isVisible())
        return;
    for(QWindow * w: QGuiApplication::allWindows()){
        if(std::strcmp(w->metaObject()->className(), "QtVirtualKeyboard::InputView") == 0){
            if(QObject *keyboard = w->findChild<QObject *>("keyboard")){
                QRect r = w->geometry();
                r.moveTop(keyboard->property("y").toDouble());
                w->setMask(r);
                return;
            }
        }
    }
}


int main(int argc, char *argv[])
{
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
#if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
  QApplication::setGraphicsSystem("raster");
#endif


    QApplication a(argc, argv);
    QObject::connect(QGuiApplication::inputMethod(), &QInputMethod::visibleChanged, &handleVisibleChanged);
    #ifdef Q_WS_QWS
    QWSServer::setCursorVisible( false );
    #endif
    a.setOverrideCursor((QCursor(Qt::BlankCursor)));                                //remove the cursor.
    QFile styleSheetFile(":/iconresource/resource/SpyBot.qss");    ///Set the styleSheet for the whole background.
    if (styleSheetFile.open(QFile::ReadOnly) == true)
    {
        qDebug ()<< "Open qss file successed!";
        QString  styleSheet = QLatin1String (styleSheetFile.readAll());
//        a.setStyleSheet(styleSheet);
    }
    QSplashScreen* splash = new QSplashScreen;
   // splash->setPixmap(QPixmap("/iconresource/resource/PV.png"));
    splash->setPixmap(QPixmap("/home/pi/IGLS2LCD/PV.jpeg"));
    splash->show();


    MainWindow w;


  //  TCPServer tcpserver;
 //   QObject::connect(&tcpserver,SIGNAL(newDataRecieved(QByteArray)),&w,SLOT(ResponseDataIn(QByteArray)));
 //   QObject::connect(&w,SIGNAL(ResponseReady(QByteArray)),&tcpserver,SIGNAL(SendResponse(QByteArray)));
 //   tcpserver.startServer();

//   QTimer::singleShot(3500,movie,SLOT(show()));
//    QTimer::singleShot(5500,&w,SLOT(showFullScreen()));
//w.show();

    w.setWindowTitle("no tile");
    w.setWindowFlag(Qt::FramelessWindowHint,true);
    //w.resize(1200,400);
    w.showFullScreen();
    return a.exec();
}
