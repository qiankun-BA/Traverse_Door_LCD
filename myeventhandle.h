#ifndef MYEVENTHANDLE_H
#define MYEVENTHANDLE_H

#include <QObject>
#include  <QtCore>
#include    <QtGui>
class MyEventhandle : public QObject
{
    Q_OBJECT
public:
    explicit MyEventhandle(QObject *parent = nullptr);

signals:
    void widgetClicked(void);

protected:
    bool eventFilter(QObject *object, QEvent *event) override;
};

#endif // MYEVENTHANDLE_H
