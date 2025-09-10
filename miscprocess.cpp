#include "miscprocess.h"
#include <QDebug>
#include <QFile>
#include <QCryptographicHash>
#include <QPixmap>
#include <QPainter>
#include<qrencode.h>

MiscProcess::MiscProcess(QObject *parent) : QObject(parent)
{

}


float MiscProcess::PresToSTD(QString strdataIn, float A4, QString strUnit)
{
    float ToSIPres;
    float dataIn = strdataIn.toFloat();

    if (strUnit =="psig")
        ToSIPres = ((dataIn * 6.894757) + A4);
    else if (strUnit =="psia")
             ToSIPres = (dataIn * 6.894757);
    else if (strUnit == "bar")
             ToSIPres = (dataIn * 100);
    else if (strUnit == "atm")
             ToSIPres = (dataIn * 101.325);
    else if (strUnit == "kgf/cm2")
             ToSIPres = (dataIn * 98.0665);
    else if (strUnit == "Torr")
             ToSIPres = (dataIn * 0.1333224);
    else if (strUnit == "inHg")
             ToSIPres = (dataIn * 3.386388);
    else if (strUnit == "inH2O")
             ToSIPres = (dataIn * 6.894757 * 0.0360912); //from internet & ATL03 project
    else if (strUnit == "kPa-g")
             ToSIPres = (dataIn + A4);
    else if (strUnit == "bar-a")
             ToSIPres = (dataIn * 100);
    else
             ToSIPres = dataIn;

//    qDebug()<<"dataIn="<<dataIn<<"A4="<<A4<<"strUnit="<<strUnit<<"ToSIPres="<<ToSIPres;
    return ToSIPres;
}



bool MiscProcess::ConfirmMsg(QString msgstr)
{
    //   QMessageBox::StandardButton reply;
       QMessageBox msgBox;
    //   QMessageBox::StandardButton reply;
   //    QString location;
       msgBox.setStyleSheet("width:500; font:30pt Arial;");
       msgBox.setInformativeText(msgstr);
       msgBox.setStandardButtons(QMessageBox::Yes|QMessageBox::No);
       //msgBox.question(this,"test","quit?",QMessageBox::Yes|QMessageBox::No);
       int reply=msgBox.exec();
       switch (reply) {
          case QMessageBox::Yes:
              return true;
              break;
          case QMessageBox::No:
              return false;
              break;
          default:
              // should never be reached
              break;
        }
   //    qDebug() << "reply= " <<reply<<"QMessageBox::Yes="<<QMessageBox::Yes<<"QMessageBox::Yes="<<QMessageBox::Yes;

       return false;
}

void MiscProcess::rebootPi()
{
    QProcess exec;

    QProcess *proc_ovpn = new QProcess(this);
    proc_ovpn->waitForFinished();
    QString Cmd = "sudo reboot";
  //  QString Cmd = "sudo sed -i 's: ssid=.*: ssid=Pixel:' /etc/wpa_supplicant/wpa_supplicant.conf";
    exec.start(Cmd);
    int res=exec.waitForStarted();
    if(! res)
        qDebug() << exec.errorString();

    exec.waitForFinished();
}


bool MiscProcess::SaveSetupFile(QString fileName,SetupStruct setup)
{

    bool USBFlashFound = false;
    QString location;
    QMessageBox msgBox;
    QString srcpath= QDir::currentPath() + "/IGLS2LCD/IGLS2LCD.db";
    // QString srcpath= QDir::currentPath() + "/IGLS2LCD/";
    qDebug()<<"source path=" <<srcpath;
    msgBox.setStyleSheet("width:500; font:30pt Arial;");
 //   cDbManager.copyfiletoUSB(srcpath,"IGLS2LCD.db");

    foreach (const QStorageInfo &storage, QStorageInfo::mountedVolumes())
    {
        qDebug()<<"storage.name" + storage.name();
        qDebug()<<"storage.path" + storage.rootPath();
        qDebug()<<storage.isValid();
        qDebug()<<storage.isReady();
        if (storage.isValid() && storage.isReady())// && (!(storage.name()).isEmpty()))
        {
            if (!storage.isReadOnly())
            {
                location = storage.rootPath();
                if (location.contains("media/pi",Qt::CaseInsensitive))
                {
                    USBFlashFound =true;
                    QString dstpath = location +"/IGLSLCD-Setup/"+fileName+".stp";  //stp is setup file ext name.
                    //QFile::copy(srcpath,dstpath);
                    qDebug()<<"dstpath:"+dstpath;
                    if (true)//savesetuptofile())
                    {
                        msgBox.setInformativeText(tr("The Setup is saved to ")+dstpath);
                        msgBox.setStandardButtons(QMessageBox::Ok);
                        msgBox.exec();
                    }
                }
            }
        }
    }
    if (!USBFlashFound)
    {
        msgBox.setInformativeText("No USB drive is connected to port!");
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
    }
}
