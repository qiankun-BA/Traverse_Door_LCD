QT  += core gui sql quick network
QT  += serialport multimedia multimediawidgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets printsupport

CONFIG += c++14

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    miscprocess.cpp \
    processdata.cpp

HEADERS += \
    General.h \
    maintenance.h \
    mainwindow.h \
    miscprocess.h \
    processdata.h

FORMS += \
    mainwindow.ui

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /home/pi/$${TARGET}
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    Readme \
    notes \
    resource/ATCinc.PNG \
    resource/Englishicon200x200.png \
    resource/Notes \
    resource/Startbnt40.png \
    resource/Startbnt40Down.png \
    resource/StopBnt.png \
    resource/StopBntDown.png \
    resource/Stopbnt.png \
    resource/TestTypeBtn.png \
    resource/TestTypeBtnDown.png \
    resource/sound/fail.mp3 \
    resource/sound/success.mp3

RESOURCES += \
    projectresource.qrc


INCLUDEPATH += /usr/local/include
INCLUDEPATH += $$PWD/../qqrencode
DEPENDPATH += $$PWD/../qqrencode

#LIBS += -lqtqrencode


INCLUDEPATH += $$PWD/lib/qrencode
DEPENDPATH += $$PWD/lib/qrencode
