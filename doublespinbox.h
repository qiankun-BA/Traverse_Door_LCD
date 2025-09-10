#ifndef DOUBLESPINBOX_H
#define DOUBLESPINBOX_H
#include <QString>
#include <QObject>
#include <QDoubleSpinBox>
#include <QWidget>
#include <QGuiApplication>

class DoubleSpinBox : public QDoubleSpinBox {
        Q_OBJECT
public:
    DoubleSpinBox(QWidget *parent = nullptr);
    DoubleSpinBox(const QString&, QWidget *parent = nullptr);

protected:
    bool event(QEvent*) override;

private:
    bool _moved = false;
    int _lastDiff = 0;
};

#endif // DOUBLESPINBOX_H
