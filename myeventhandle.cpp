#include "myeventhandle.h"
#include <QDebug>

MyEventhandle::MyEventhandle(QObject *parent) : QObject(parent)
{

}

bool MyEventhandle::eventFilter(QObject *object, QEvent *event)
{
    qDebug() <<"MyEventhandle QEvent=." <<event->type();

     //if (event->type() == QEvent::InputMethodQuery)
    if ((object->objectName() == "dateEdit")||(object->objectName() == "timeEdit_2"))//||(object->objectName() == "dateTimeEdit"))
     {
        if ((event->type() == QEvent::Leave) ||(event->type() == QEvent::HoverLeave)  ||(event->type() == QEvent::InputMethodQuery)||(event->type() == QEvent::HoverMove))
        {
             qDebug() <<"QEvent=." <<event->type()<<object->objectName();
             QGuiApplication::inputMethod()->setVisible(false);
             return true;
        }
        return false;
     }
     return false;
}
