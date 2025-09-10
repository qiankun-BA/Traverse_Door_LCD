#ifndef GLOBAL_H
#define GLOBAL_H
#include <QtGlobal>
#include<QTranslator>

    QT_BEGIN_NAMESPACE
    class QString;
    QT_END_NAMESPACE

    extern QString gstrlanguage;
    extern QString gstrpassword;
    extern QTranslator t;
    extern QTranslator TrOnline;
    extern qint8 gkeyfiletype;
    extern float A4;
#endif // GLOBAL_H
