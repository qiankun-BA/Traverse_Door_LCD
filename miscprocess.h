#ifndef MISCPROCESS_H
#define MISCPROCESS_H

#include <QObject>
#include <qrencode.h>
#include "General.h"
#include "inc/qrcodegen.hpp"
#include <QDirIterator>
#include  <QStorageInfo>
#include <QProcess>

class MiscProcess : public QObject
{
    Q_OBJECT
public:
    explicit MiscProcess(QObject *parent = nullptr);
    float PresToSTD(QString strdataIn, float A4,QString strUnit);
    bool CreateQRCode(ResultStruct result);
    bool SaveSetupFile(QString fileDir,SetupStruct setup);
    bool LoadSetupFile(QString fileDir);
    bool ConfirmMsg(QString msgstr);
    void rebootPi(void);


private:
//    QString encodeText(const QString &rawText, const QString &key);
//    QString decodeText(const QString &hexEncodedText, const QString &key);
signals:

};

#endif // MISCPROCESS_H
