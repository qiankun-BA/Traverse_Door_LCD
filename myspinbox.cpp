#include "myspinbox.h"

MySpinBox::MySpinBox()
{

}

void MySpinBox::focusInEvent(QFocusEvent *e)
{
    if (e->reason() == Qt::MouseFocusReason)
    {
        qDebug()<<"mouse focused!";
    }
}
