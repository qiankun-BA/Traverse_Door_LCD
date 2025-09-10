
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#  include <QDesktopWidget>
#endif
#include <QScreen>
#include <QPoint>
#include <QMetaEnum>
#include <QtSerialPort/QSerialPort>
#include "serverthread.h"
#include "lineedit.h"
//#include "inc/bridge.h"
//#include "inc/device.h"
#include <QDateTime>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    m_connectedbefore =false;
    m_hidewarning =false;
    m_zoomfull = false;
    m_LCDStart = false;
    m_downloadCount =0;
    setAttribute(Qt::WA_AcceptTouchEvents);
    m_pageindex=0;
    m_startcopycsv = false;
    //    databaseoperate cDbManager("/home/pi/IGLS2LCD/IGLS2LCD.db");
    ui->setupUi(this);
    intialSerialPort();
    //  player = new QMediaPlayer;
    readINISetting();

    connect(&dataTimer, SIGNAL(timeout()), this, SLOT(TimerEvent()));
    connect(&dataTimer, SIGNAL(timeout()), &cProcessData, SLOT(TimerEvent()));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page1(void)),this,SLOT(UpdateSetting_Page1(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page2(void)),this,SLOT(UpdateSetting_Page2(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page3(void)),this,SLOT(UpdateSetting_Page3(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page4(void)),this,SLOT(UpdateSetting_Page4(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page5(void)),this,SLOT(UpdateSetting_Page5(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page6(void)),this,SLOT(UpdateSetting_Page6(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page7(void)),this,SLOT(UpdateSetting_Page7(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page8(void)),this,SLOT(UpdateSetting_Page8(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page_Test_Pitch(void)),this,SLOT(UpdateSetting_Page_Test_Pitch(void)));
    QObject::connect(&cProcessData,SIGNAL(UpdateSetting_Page_Test_Nose(void)),this,SLOT(UpdateSetting_Page_Test_Nose(void)));
    //   QObject::connect(&cProcessData,SIGNAL(sig_startScreenSaver(bool)),this,SLOT(startScreenSaver()));
    //   connect (this,SIGNAL(RecordLog(QString)),this,SLOT(RecordLog(QString)))

    dataTimer.start(20);

    //   ArrowbntShowHide(0);

    ui->lbl_cycleInterval->setVisible(ui->chk_autocycle->isChecked());
    ui->spinBox_CycleTime->setVisible(ui->chk_autocycle->isChecked());
    ui->txt_EventLog->setStyleSheet("QTextEdit QScrollBar:vertical {width:40px;}");
    ui->txt_EventLog_From_Board->setStyleSheet("QTextEdit QScrollBar:vertical {width:40px;}");
    ui->txt_EventLog->setTextColor(QColor("white"));
    ui->txt_EventLog_From_Board->setTextColor(QColor("white"));
}


MainWindow::~MainWindow()
{
    delete ui;
    serial->close();
}

/***************************************************************
 * Record the event
 * ************************************************************/

void MainWindow::RecordLog(QString logstr)
{
    // Get current time
    QTime currentTime = QTime::currentTime();
    ui->txt_EventLog->append(logstr+" at " + currentTime.toString() +"\n");
    // Print current date and time
    qDebug() << logstr<<" at " << currentTime.toString() + "\n";
}


QString wholestr;
QString str;
void MainWindow::serialReadyRead()
{
    QByteArray data = serial->readAll();

    str+=QString(data);

    if (str.contains('\r',Qt::CaseInsensitive))
    {
        wholestr = str;//found
        str.clear();
        //qDebug() <<"Prepare " + wholestr;
        if (wholestr.length()<2000)
        {
            cProcessData.ProcessSerialRxData(wholestr);
            realtimeDataSlot();
        }
        m_connectedbefore = true;
    }
    else
    {   // if(!serial->setStopBits(QSerialPort::OneStop))
        wholestr.clear();
    } // not found

    TimeoutCounts=0;
}

void MainWindow::intialSerialPort()
{
    // QSerialPort serial;
    serial = new QSerialPort(this);
    //serial->setPortName("/dev/ttyS0");//UART
    serial->setPortName("/dev/ttyUSB0");  //USB
    if(!serial->setBaudRate(QSerialPort::Baud115200 , QSerialPort::AllDirections))
        qDebug() << serial->errorString();
    if(!serial->setDataBits(QSerialPort::Data8))
        qDebug() << "Set error2";//serial->errorString();
    if(!serial->setParity(QSerialPort::NoParity))
        qDebug() << "Set error3";//serial->errorString();
    if(!serial->setFlowControl(QSerialPort::NoFlowControl))
        qDebug() << "Set error4";//serial->errorString();
    if(!serial->setStopBits(QSerialPort::OneStop))
        qDebug() << "Set error5";//serial->errorString();
    if(!serial->open(QIODevice::ReadWrite))
        qDebug() << serial->errorString();
    qDebug() << serial->bytesAvailable();
    //   while(true)
    //   {
    if (serial->isOpen()) {
    } else {
        qDebug() << "UTRA OPEN ERROR: ";// << serial.errorString();
    }
    connect(serial, SIGNAL(readyRead()),this, SLOT(serialReadyRead()));

    if(serial->isOpen()==true)
    {
        serial -> write("> \n");
    }
}



void MainWindow::PIMsgbox(QString msgstr)
{
 //   QMessageBox::StandardButton reply;
    QMessageBox msgBox;
//    QString location;
    msgBox.setStyleSheet("width:500; font:30pt Arial;");
    msgBox.setInformativeText(msgstr);
 //   msgBox.setStandardButtons(QMessageBox::Yes|QMessageBox::No);
      msgBox.exec();
}

// Try to get the touch event, but maybe not needed any more.
bool MainWindow::event(QEvent *event)
{

        const auto keyboard_rect = QGuiApplication::inputMethod()->keyboardRectangle();
        const auto keyboard_visible = QGuiApplication::inputMethod()->isVisible();
        const auto global_y = QCursor::pos().ry();//QWidget::mapToGlobal(rect().topLeft()).y() + height();
        const auto k_global_y = keyboard_rect.topLeft().y();
        // QPoint pos0 = QCursor::pos();
        const auto diff = k_global_y - global_y;
        static QRect g;
        const auto need_to_move = diff < 0;
        /* move main widget */
        if (keyboard_visible && !_moved && need_to_move ) {
            qDebug()<<"diff="<<diff<<"global_y="<<global_y <<"k_global_y"<<k_global_y;
            _moved = true;
            _lastDiff = diff;
            g = ui->stackedWidget->geometry();//parentWidget()->frameGeometry();
            // parentWidget()->move(g.x(), g.y() - qAbs(_lastDiff));
            ui->stackedWidget->move(g.x(), g.y() - k_global_y );
        }
        if (keyboard_visible && !_moved )
            _moved = true;

        /* roll back */
        if (!keyboard_visible && _moved) {
            // ui->stackedWidget->move(g.x(), g.y());
            ui->stackedWidget->move(0, -190);
            _moved = false;
            qDebug()<<"_moved="<<_moved;
            // const auto g = parentWidget()->frameGeometry();
            // ui->cmdStart->move(g.x(), g.y() + qAbs(_lastDiff));
        }

    return QWidget::event(event);
}


void MainWindow::realtimeDataSlot()
{
    if (cProcessData.Pre_braunIO.Braun_Op != cProcessData.braunIO.Braun_Op )
    {
        if (cProcessData.braunIO.Braun_Op == "1")
        {

            ui->lbl_Braun_OP_Status->setText("ON");//
            ui->lbl_Braun_OP_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Braun OP is turned On.");
        }
        else
        {
            ui->lbl_Braun_OP_Status->setText("OFF");//
            ui->lbl_Braun_OP_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
        }
        RecordLog("Braun OP is turned Off.");
    }
    if (cProcessData.Pre_braunIO.Conv_Disable != cProcessData.braunIO.Conv_Disable )
    {
        if (cProcessData.braunIO.Conv_Disable == "1")
        {
            ui->lbl_Conversion_Disable_Status->setText("ON");//
            ui->lbl_Conversion_Disable_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Conversion button is turned On.");
        }
        else
        {
            ui->lbl_Conversion_Disable_Status->setText("OFF");//
            ui->lbl_Conversion_Disable_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Conversion button is turned Off.");
        }
    }
    if (cProcessData.Pre_braunIO.Door_Ajar != cProcessData.braunIO.Door_Ajar )
    {
        if (cProcessData.braunIO.Door_Ajar == "1")
        {
            ui->lbl_Door_Ajar_Status->setText("ON");//
            ui->lbl_Door_Ajar_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Door ajar is turned On.");
        }
        else
        {
            ui->lbl_Door_Ajar_Status->setText("OFF");//
            ui->lbl_Door_Ajar_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Door ajar is turned off.");
        }
    }
    if (cProcessData.Pre_braunIO.Latched_Switch != cProcessData.braunIO.Latched_Switch )
    {
        if (cProcessData.braunIO.Latched_Switch == "1")
        {
            ui->lbl_Latch_Switch_Status->setText("ON");//
            ui->lbl_Latch_Switch_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Latched_Switch is turned On.");
        }
        else
        {
            ui->lbl_Latch_Switch_Status->setText("OFF");//
            ui->lbl_Latch_Switch_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Latched_Switch is turned Off.");
        }
    }
    if (cProcessData.Pre_braunIO.Kneel_Disabled != cProcessData.braunIO.Kneel_Disabled )
    {
        if (cProcessData.braunIO.Kneel_Disabled == "1")
        {
            ui->lbl_Kneel_Disabled_Status->setText("ON");//
            ui->lbl_Kneel_Disabled_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Kneel_Disabled is turned On.");
        }
        else
        {
            ui->lbl_Kneel_Disabled_Status->setText("OFF");//
            ui->lbl_Kneel_Disabled_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Kneel_Disabled is turned Off.");
        }
    }
    if (cProcessData.Pre_braunIO.Lock_Status != cProcessData.braunIO.Lock_Status )
    {
        if (cProcessData.braunIO.Lock_Status == "1")
        {
            ui->lbl_Lock_Status->setText("Locked");//
            ui->lbl_Lock_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Kneel_Disabled is turned On.");
        }
        else
        {
            ui->lbl_Lock_Status->setText("Unlocked");//
            ui->lbl_Lock_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Kneel_Disabled is turned Off.");
        }
    }

    if (cProcessData.Pre_braunIO.Outside_Handle != cProcessData.braunIO.Outside_Handle )
    {
        if (cProcessData.braunIO.Outside_Handle == "1")
        {
            ui->lbl_Outside_Handle_Status->setText("ON");//
            ui->lbl_Outside_Handle_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Outside_Handle is turned On.");
        }
        else
        {
            ui->lbl_Outside_Handle_Status->setText("OFF");//
            ui->lbl_Outside_Handle_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Outside_Handle is turned Off.");
        }
    }
    if (cProcessData.Pre_braunIO.Full_Door_Open != cProcessData.braunIO.Full_Door_Open )
    {
        if (cProcessData.braunIO.Full_Door_Open == "1")
        {
            ui->lbl_Full_Open_Status->setText("ON");//
            ui->lbl_Full_Open_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Full_Door_Open is turned On.");
        }
        else
        {
            ui->lbl_Full_Open_Status->setText("OFF");//
            ui->lbl_Full_Open_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Full_Door_Open is turned Off.");
        }
    }
    if (cProcessData.Pre_braunIO.Bump_Strip != cProcessData.braunIO.Bump_Strip )
    {
        if (cProcessData.braunIO.Bump_Strip == "1")
        {
            ui->lbl_Bump_Strip_Status->setText("ON");//
            ui->lbl_Bump_Strip_Status->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Bump_Strip is turned On.");
        }
        else
        {
            ui->lbl_Bump_Strip_Status->setText("OFF");//
            ui->lbl_Bump_Strip_Status->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Bump_Strip is turned Off.");
        }
    }
    cProcessData.Pre_braunIO = cProcessData.braunIO;

    if (cProcessData.Pre_braunDO.Clutch != cProcessData.braunDO.Clutch)
    {
        if (cProcessData.braunDO.Clutch == "1")
        {

            ui->lbl_Clutch->setText("ON");//
            ui->lbl_Clutch->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Clutch commnad is turned On.");
        }
        else
        {
            ui->lbl_Clutch->setText("OFF");//
            ui->lbl_Clutch->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Clutch commnad is turned Off.");
        }
    }
    if (cProcessData.Pre_braunDO.Latch != cProcessData.braunDO.Latch)
    {
        if (cProcessData.braunDO.Latch == "1")
        {

            ui->lbl_Latch->setText("ON");//
            ui->lbl_Latch->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("Latch commnad is turned On.");
        }
        else
        {
            ui->lbl_Latch->setText("OFF");//
            ui->lbl_Latch->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("Latch commnad is turned Off.");
        }
    }
    if (cProcessData.Pre_braunDO.ReleaseEn != cProcessData.braunDO.ReleaseEn)
    {
        if (cProcessData.braunDO.ReleaseEn == "1")
        {

            ui->lbl_Release_En->setText("ON");//
            ui->lbl_Release_En->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("ReleaseEn commnad is turned On.");
        }
        else
        {
            ui->lbl_Release_En->setText("OFF");//
            ui->lbl_Release_En->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("ReleaseEn commnad is turned Off.");
        }
    }
    if (cProcessData.Pre_braunDO.ReleaseTrig != cProcessData.braunDO.ReleaseTrig)
    {
        if (cProcessData.braunDO.ReleaseTrig == "1")
        {

            ui->lbl_Release_Trig->setText("ON");//
            ui->lbl_Release_Trig->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("ReleaseEn commnad is turned On.");
        }
        else
        {
            ui->lbl_Release_Trig->setText("OFF");//
            ui->lbl_Release_Trig->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("ReleaseEn commnad is turned Off.");
        }
    }
    if (cProcessData.Pre_braunDO.Lock_Coil != cProcessData.braunDO.Lock_Coil)
    {
        if (cProcessData.braunDO.Lock_Coil == "1")
        {

            ui->lbl_Lock_coil->setText("ON");//
            ui->lbl_Lock_coil->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("ReleaseEn commnad is turned On.");
        }
        else
        {
            ui->lbl_Lock_coil->setText("OFF");//
            ui->lbl_Lock_coil->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("ReleaseEn commnad is turned Off.");
        }
    }

    if (cProcessData.Pre_braunDO.LEDWhite != cProcessData.braunDO.LEDWhite)
    {
        if (cProcessData.braunDO.LEDWhite == "1")
        {

            ui->lbl_WhiteLED->setText("ON");//
            ui->lbl_WhiteLED->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("LEDWhite is turned On.");
        }
        else
        {
            ui->lbl_WhiteLED->setText("OFF");//
            ui->lbl_WhiteLED->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("LEDWhite is turned Off.");
        }
    }
    if (cProcessData.Pre_braunDO.LEDYellow != cProcessData.braunDO.LEDYellow)
    {
        if (cProcessData.braunDO.LEDYellow == "1")
        {

            ui->lbl_YellowLED->setText("ON");//
            ui->lbl_YellowLED->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("LEDYellow is turned On.");
        }
        else
        {
            ui->lbl_YellowLED->setText("OFF");//
            ui->lbl_YellowLED->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("LEDYellow is turned Off.");
        }
    }
    if (cProcessData.Pre_braunDO.LEDRed != cProcessData.braunDO.LEDRed)
    {
        if (cProcessData.braunDO.LEDRed == "1")
        {

            ui->lbl_RedLED->setText("ON");//
            ui->lbl_RedLED->setStyleSheet("QLabel { background-color : green; color : yellow; }");
            RecordLog("LEDRed is turned On.");
        }
        else
        {
            ui->lbl_RedLED->setText("OFF");//
            ui->lbl_RedLED->setStyleSheet("QLabel { background-color : orange; color : yellow; }");
            RecordLog("LEDRed is turned Off.");
        }
    }
    cProcessData.Pre_braunDO = cProcessData.braunDO;

    ui->lbl_Open_Motor_Cur_Reading->setText(cProcessData.braunIO.Open_Motor_Cur);
    ui->lbl_Close_Motor_Cur_Reading->setText(cProcessData.braunIO.Close_Motor_Cur);
    ui->lbl_Encoder_Reading->setText(cProcessData.braunIO.Encode_Reading);
    ui->lbl_Step_Status->setText(cProcessData.braunIO.Step);
    ui->lbl_Angle_X->setText(cProcessData.braunIO.AngleX);
    ui->lbl_Angle_Y->setText(cProcessData.braunIO.AngleY);
    ui->lbl_Angle_Z->setText(cProcessData.braunIO.AngleZ);

    ui->lbl_Door_Speed_Cal->setText(cProcessData.braunIO.Door_speed);
    ui->lbl_Start_Open_Speed_Set->setText(cProcessData.braunIO.Motor_Start_Open);
    ui->lbl_Open_Speed_Set->setText(cProcessData.braunIO.Motor_Opening);
    ui->lbl_Near_Opened_Speed_Set->setText(cProcessData.braunIO.Motor_Near_Opened);
    ui->lbl_Start_Close_Speed_Set->setText(cProcessData.braunIO.Motor_Start_Close);
    ui->lbl_Closing_Speed_Set->setText(cProcessData.braunIO.Motor_Closing);
    ui->lbl_Near_Closed_Speed_Set->setText(cProcessData.braunIO.Motor_Near_Closed);
    ui->lbl_Unlatch_Pull_Motor->setText(cProcessData.braunIO.Motor_Unlatch);
    ui->lbl_Unlatch_Time->setText(cProcessData.braunIO.Unlatch_Time);

    ui->lbl_Nose_Angle_Cal->setText(cProcessData.braunIO.NoseAngle);
    ui->lbl_Side_Angle_Cal->setText(cProcessData.braunIO.SideAngle);
    ui->lbl_Sensor_Temperature->setText(cProcessData.braunIO.Sensor_Temp);
    if ((cProcessData.braunIO.NoseAngle.toFloat()>12) || (cProcessData.braunIO.NoseAngle.toFloat()<-12))
        ui->lbl_Nose_Angle_Cal->setStyleSheet("QLabel { background-color : Red; color : white; }");
    else
        ui->lbl_Nose_Angle_Cal->setStyleSheet("QLabel { background-color : Black; color : white; }");
    if ((cProcessData.braunIO.SideAngle.toFloat()>12) || (cProcessData.braunIO.SideAngle.toFloat()<-12))
        ui->lbl_Side_Angle_Cal->setStyleSheet("QLabel { background-color : Red; color : white; }");
    else
        ui->lbl_Side_Angle_Cal->setStyleSheet("QLabel { background-color : Black; color : white; }");
    //qDebug()<<"cProcessData.braunIO.NoseAngle.toInt()=" << cProcessData.braunIO.NoseAngle.toInt();
    if (cProcessData.pre_CAN_status.Park_stat != cProcessData.CAN_status.Park_stat)
    {
        if (cProcessData.CAN_status.Park_stat == "0")
        {
            ui->lbl_Park->setText("Parked");
            ui->lbl_Park->setStyleSheet("QLabel { background-color : green; color : black; }");
        }
        else
        {
            ui->lbl_Park->setText("Not Parked");
            ui->lbl_Park->setStyleSheet("QLabel { background-color : Orange; color : black; }");
        }
    }
    if (cProcessData.pre_CAN_status.Ramp_stat != cProcessData.CAN_status.Ramp_stat)
    {
        if (cProcessData.CAN_status.Ramp_stat == "2")
        {
            ui->lbl_Ramp->setText("Ramp Extended!");
            ui->lbl_Ramp->setStyleSheet("QLabel { background-color : green; color : black; }");
            RecordLog("Ramp Extended.");
        }
        else if (cProcessData.CAN_status.Ramp_stat == "1")
        {
            ui->lbl_Ramp->setText("Ramp Stewed");
            ui->lbl_Ramp->setStyleSheet("QLabel { background-color : Orange; color : black; }");
            RecordLog("Ramp Stewed.");
        }
        else
        {
            ui->lbl_Ramp->setText("Ramp Moving");
            ui->lbl_Ramp->setStyleSheet("QLabel { background-color : Yellow; color : black; }");
            RecordLog("Ramp Moving.");
        }
    }
    if (cProcessData.pre_CAN_status.Kneel_stat != cProcessData.CAN_status.Kneel_stat)
    {
        if (cProcessData.CAN_status.Kneel_stat == "1")
        {
            ui->lbl_Kneel->setText("Kneeled");
            ui->lbl_Kneel->setStyleSheet("QLabel { background-color : green; color : black; }");
            RecordLog("Kneeled.");
        }
        else
        {
            ui->lbl_Kneel->setText("Un_Kneeled");
            ui->lbl_Kneel->setStyleSheet("QLabel { background-color : Orange; color : black; }");
            RecordLog("Un_Kneeled.");
        }
    }
    if (cProcessData.StrDoorBoardEvent.length()>1)
    {
        QTime currentTime = QTime::currentTime();
        ui->txt_EventLog_From_Board->append(cProcessData.StrDoorBoardEvent + " at " + currentTime.toString() +"\n");
        cProcessData.StrDoorBoardEvent ="";
    }

    cProcessData.pre_CAN_status = cProcessData.CAN_status;
    show_error_msg(cProcessData.braunIO.Error_Code);
    show_Door_Stat(cProcessData.braunIO.Door_stat);

    ui->lbl_CAN_MSG->setText(cProcessData.CANMsg);
    if (cProcessData.DoorBoardVersion2.size()==1)
        cProcessData.DoorBoardVersion2 = "0" + cProcessData.DoorBoardVersion2;
    ui->lbl_DoorBoard_Version->setText(cProcessData.DoorBoardVersion1+"."+cProcessData.DoorBoardVersion2);
}



bool MainWindow::CheckUSBDriveStatus()
{
    bool  usbstatue = false;
    QString location;
    foreach (const QStorageInfo &storage, QStorageInfo::mountedVolumes())
    {
        if (storage.isValid() && storage.isReady() && (storage.bytesAvailable()>100))// && (!(storage.name()).isEmpty()))
        {
            if ((!storage.isReadOnly()) && storage.bytesFree()>10000000)
            {
                location = storage.rootPath();
                if (location.contains("media/pi",Qt::CaseInsensitive))
                {
                    usbstatue = true;
//                    if (gkeyfiletype == 0)
//                    {
//                        gkeyfiletype = simpleCrypt.DecryptKey(location+"/IGLSKey.dat");
 //                       qDebug()<< "gkeyfiletype="<<gkeyfiletype;
//                    }
                    if (!m_UpdateFileExit )     //if upgrade file is found, then show the message to upgrade firmware
                    {
                        if (QFile::exists(location+"/IGLS2LCD.7z"))
                        {
                            m_UpdateFileExit = true;
                            if (miscprocess.ConfirmMsg("Upgrade file is exist in USB Drive, Do you want to update the LCD firmware?"))
                            {
                                qDebug()<< "location="<<location;
                                QString dstpath = "/home/pi/IGLS2LCD/IGLS2LCD.7z";
 //                               QFile::copy(location + "/IGLS2LCD.7z",dstpath);

                                QFile::remove(location + "/IGLS2LCD");
                                QProcess exec;

                                QProcess *proc_ovpn = new QProcess(this);
                                proc_ovpn->waitForFinished();
                                QString Cmd = "sudo cp -fr \"" + location + "/IGLS2LCD.7z\" " + "\"" + "/home/pi/IGLS2LCD";
                                qDebug()<< "Cmd=" <<Cmd;
                              //  QString Cmd = "sudo sed -i 's: ssid=.*: ssid=Pixel:' /etc/wpa_supplicant/wpa_supplicant.conf";
                                exec.start(Cmd);
                                int res=exec.waitForStarted();
                                if(! res)
                                    qDebug() << exec.errorString();

                                exec.waitForFinished();

                                //QFile::remove("/home/pi/IGLS2LCD/IGLS2LCD");

                                PIMsgbox(tr("Upgrade Done, Please power cycle ME :-).."));
                                m_preparereboot = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return usbstatue;
}

void MainWindow::TimerEvent()
{
    if (m_Page1_download_index > 0)
    {
        downloadpage1(m_Page1_download_index);
        m_Page1_download_index--;
    }
    if (m_Page2_download_index > 0)
    {
        downloadpage2(m_Page2_download_index);
        m_Page2_download_index--;
    }
    if (m_Page3_download_index > 0)
    {
        downloadpage3(m_Page3_download_index);
        m_Page3_download_index--;
    }
    if (m_Page4_download_index > 0)
    {
        downloadpage4(m_Page4_download_index);
        m_Page4_download_index--;
    }
    if (m_Page5_download_index > 0)
    {
        downloadpage5(m_Page5_download_index);
        m_Page5_download_index--;
    }
    if (m_Page6_download_index > 0)
    {
        downloadpage6(m_Page6_download_index);
        m_Page6_download_index--;
    }
    if (m_Page7_download_index > 0)
    {
        downloadpage7(m_Page7_download_index);
        m_Page7_download_index--;
    }
    if (m_Page8_download_index > 0)
    {
        downloadpage8(m_Page8_download_index);
        m_Page8_download_index--;
    }

    if (m_Page_Pitch_Test_Unlatch_Time_download_index > 0)
    {
        downloadpage_pitch_test_Unlatch_Time(m_Page_Pitch_Test_Unlatch_Time_download_index);
        m_Page_Pitch_Test_Unlatch_Time_download_index--;
    }

    if (m_Page_Pitch_Test_download_index > 0)
    {
        downloadpage_pitch_test(m_Page_Pitch_Test_download_index);
        m_Page_Pitch_Test_download_index--;
        if (m_Page_Pitch_Test_download_index == 0)
            m_Page_Pitch_Test_Unlatch_Time_download_index = 7;
    }

    if (m_Page_Nose_Test_Unlatch_Time_download_index > 0)
    {
        downloadpage_nose_test_Unlatch_Time(m_Page_Nose_Test_Unlatch_Time_download_index);
        m_Page_Nose_Test_Unlatch_Time_download_index--;
    }
    if (m_Page_Nose_Test_download_index > 0)
    {
        downloadpage_nose_test(m_Page_Nose_Test_download_index);
        m_Page_Nose_Test_download_index--;
        if (m_Page_Nose_Test_download_index == 0)
            m_Page_Nose_Test_Unlatch_Time_download_index = 7;
    }
     m_usbdrivestatus = CheckUSBDriveStatus();

    if (serial->isOpen() == true)
    {
        serial->write("#Run;\r");
    }

}
/*
 * group: 8:Pitch;   9:Nose
 * row: Nose angle: 0: >12;   1: 9 to 12;  2:5 to 9;........6: -12 to -9; 7: <-12
 * col: 0:Start open;  1: opening; 2: end open; 3: star close; 4:closing; 5: end close; 6: unlatch time
*/
void MainWindow::Download_Test_Page_to_Board (int col, int row, int group, int value)
{
    QString msg = "#C;" + QString::number(group) +','+ QString::number(row)+','+ QString::number(col)+','+ QString::number(value) ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

//"#B;1,0,1,100;"
void MainWindow::downloadtoboard(int col, int row, int page, int value)
{
    QString msg = "#B;" + QString::number(col) +','+ QString::number(row)+','+ QString::number(page)+','+ QString::number(value) ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::downloadpage1(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        on_spinBox_V_start_12_10_editingFinished();
        break;
    case 2:
        on_spinBox_V_start_4_8_editingFinished();
        break;
    case 3:
        on_spinBox_V_start_8_10_editingFinished();
        break;
    case 4:
        on_spinBox_V_start_0_4_editingFinished();
        break;
    case 5:
        on_spinBox_V_start_N4_0_editingFinished();
        break;
    case 6:
        on_spinBox_V_start_N8_N4_editingFinished();
        break;
    case 7:
        on_spinBox_V_start_N10_N8_editingFinished();
        break;
    case 8:
        on_spinBox_V_start_N12_N10_editingFinished();
        break;
    case 9:
        on_spinBox_V_open_12_10_editingFinished();
        break;
    case 10:
        on_spinBox_V_open_8_10_editingFinished();
        break;
    case 11:
        on_spinBox_V_open_4_8_editingFinished();
        break;
    case 12:
        on_spinBox_V_open_0_4_editingFinished();
        break;
    case 13:
        on_spinBox_V_open_N4_0_editingFinished();
        break;
    case 14:
        on_spinBox_V_open_N8_N4_editingFinished();
        break;
    case 15:
        on_spinBox_V_open_N10_N8_editingFinished();
        break;
    case 16:
        on_spinBox_V_open_N12_N10_editingFinished();
        break;
    case 17:
        on_spinBox_V_end_12_10_editingFinished();
        break;
    case 18:
        on_spinBox_V_end_8_10_editingFinished();
        break;
    case 19:
        on_spinBox_V_end_4_8_editingFinished();
        break;
    case 20:
        on_spinBox_V_end_0_4_editingFinished();
        break;
    case 21:
        on_spinBox_V_end_N4_0_editingFinished();
        break;
    case 22:
        on_spinBox_V_end_N8_N4_editingFinished();
        break;
    case 23:
        on_spinBox_V_end_N10_N8_editingFinished();
        break;
    case 24:
        on_spinBox_V_end_N12_N10_editingFinished();
        break;
    case 25:
        on_spinBox_V_start_close_12_10_editingFinished();
        break;
    case 26:
        on_spinBox_V_start_close_8_10_editingFinished();
        break;
    case 27:
        on_spinBox_V_start_close_4_8_editingFinished();
        break;
    case 28:
        on_spinBox_V_start_close_0_4_editingFinished();
        break;
    case 29:
        on_spinBox_V_start_close_N4_0_editingFinished();
        break;
    case 30:
        on_spinBox_V_start_close_N8_N4_editingFinished();
        break;
    case 31:
        on_spinBox_V_start_close_N10_N8_editingFinished();
        break;
    case 32:
        on_spinBox_V_start_close_N12_N10_editingFinished();
        break;
    case 33:
        on_spinBox_V_close_10_12_editingFinished();
        break;
    case 34:
        on_spinBox_V_close_8_10_editingFinished();
        break;
    case 35:
        on_spinBox_V_close_4_8_editingFinished();
        break;
    case 36:
        on_spinBox_V_close_0_4_editingFinished();
        break;
    case 37:
        on_spinBox_V_close_N4_0_editingFinished();
        break;
    case 38:
        on_spinBox_V_close_N8_N4_editingFinished();
        break;
    case 39:
        on_spinBox_V_close_N10_N8_editingFinished();
        break;
    case 40:
        on_spinBox_V_close_N12_N10_editingFinished();
        break;
    case 41:
        on_spinBox_V_End_Close_10_12_editingFinished();
        break;
    case 42:
        on_spinBox_V_End_close_8_10_editingFinished();
        break;
    case 43:
        on_spinBox_V_End_close_4_8_editingFinished();
        break;
    case 44:
        on_spinBox_V_End_close_0_4_editingFinished();
        break;
    case 45:
        on_spinBox_V_End_close_N4_0_editingFinished();
        break;
    case 46:
        on_spinBox_V_End_close_N8_N4_editingFinished();
        break;
    case 47:
        on_spinBox_V_End_close_N10_N8_editingFinished();
        break;
    case 48:
        on_spinBox_V_End_close_N12_N10_editingFinished();
        break;

    }
}



void MainWindow::downloadpage2(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 1, ui->spinBox_V_start_12_10_1->value());
        break;
    case 2:
        downloadtoboard(1, 1, 1, ui->spinBox_V_start_8_10_1->value());
        break;
    case 3:
        downloadtoboard(1, 2, 1, ui->spinBox_V_start_4_8_1->value());
        break;
    case 4:
        downloadtoboard(1, 3, 1, ui->spinBox_V_start_0_4_1->value());
        break;
    case 5:
        downloadtoboard(1, 4, 1, ui->spinBox_V_start_N4_0_1->value());
        break;
    case 6:
        downloadtoboard(1, 5, 1, ui->spinBox_V_start_N8_N4_1->value());
        break;
    case 7:
        downloadtoboard(1, 6, 1, ui->spinBox_V_start_N10_N8_1->value());
        break;
    case 8:
        downloadtoboard(1, 7, 1, ui->spinBox_V_start_N12_N10_1->value());
        break;
    case 9:
        downloadtoboard(2, 0, 1, ui->spinBox_V_open_12_10_1->value());
        break;
    case 10:
        downloadtoboard(2, 1, 1, ui->spinBox_V_open_8_10_1->value());
        break;
    case 11:
        downloadtoboard(2, 2, 1, ui->spinBox_V_open_4_8_1->value());
        break;
    case 12:
        downloadtoboard(2, 3, 1, ui->spinBox_V_open_0_4_1->value());
        break;
    case 13:
        downloadtoboard(2, 4, 1, ui->spinBox_V_open_N4_0_1->value());
        break;
    case 14:
        downloadtoboard(2, 5, 1, ui->spinBox_V_open_N8_N4_1->value());
        break;
    case 15:
        downloadtoboard(2, 6, 1, ui->spinBox_V_open_N10_N8_1->value());
        break;
    case 16:
        downloadtoboard(2, 7, 1, ui->spinBox_V_open_N12_N10_1->value());
        break;
    case 17:
        downloadtoboard(3, 0, 1, ui->spinBox_V_end_12_10_1->value());
        break;
    case 18:
        downloadtoboard(3, 1, 1, ui->spinBox_V_end_8_10_1->value());
        break;
    case 19:
        downloadtoboard(3, 2, 1, ui->spinBox_V_end_4_8_1->value());
        break;
    case 20:
        downloadtoboard(3, 3, 1, ui->spinBox_V_end_0_4_1->value());
        break;
    case 21:
        downloadtoboard(3, 4, 1, ui->spinBox_V_end_N4_0_1->value());
        break;
    case 22:
        downloadtoboard(3, 5, 1, ui->spinBox_V_end_N8_N4_1->value());
        break;
    case 23:
        downloadtoboard(3, 6, 1, ui->spinBox_V_end_N10_N8_1->value());
        break;
    case 24:
        downloadtoboard(3, 7, 1, ui->spinBox_V_end_N12_N10_1->value());
        break;
    case 25:
        downloadtoboard(5, 0, 1, ui->spinBox_V_start_close_12_10_1->value());
        break;
    case 26:
        downloadtoboard(5, 1, 1, ui->spinBox_V_start_close_8_10_1->value());
        break;
    case 27:
        downloadtoboard(5, 2, 1, ui->spinBox_V_start_close_4_8_1->value());
        break;
    case 28:
        downloadtoboard(5, 3, 1, ui->spinBox_V_start_close_0_4_1->value());
        break;
    case 29:
        downloadtoboard(5, 4, 1, ui->spinBox_V_start_close_N4_0_1->value());
        break;
    case 30:
        downloadtoboard(5, 5, 1, ui->spinBox_V_start_close_N8_N4_1->value());
        break;
    case 31:
        downloadtoboard(5, 6, 1, ui->spinBox_V_start_close_N10_N8_1->value());
        break;
    case 32:
        downloadtoboard(5, 7, 1, ui->spinBox_V_start_close_N12_N10_1->value());
        break;
    case 33:
        downloadtoboard(6, 0, 1, ui->spinBox_V_close_10_12_1->value());
        break;
    case 34:
        downloadtoboard(6, 1, 1, ui->spinBox_V_close_8_10_1->value());
        break;
    case 35:
        downloadtoboard(6, 2, 1, ui->spinBox_V_close_4_8_1->value());
        break;
    case 36:
        downloadtoboard(6, 3, 1, ui->spinBox_V_close_0_4_1->value());
        break;
    case 37:
        downloadtoboard(6, 4, 1, ui->spinBox_V_close_N4_0_1->value());
        break;
    case 38:
        downloadtoboard(6, 5, 1, ui->spinBox_V_close_N8_N4_1->value());
        break;
    case 39:
        downloadtoboard(6, 6, 1, ui->spinBox_V_close_N10_N8_1->value());
        break;
    case 40:
        downloadtoboard(6, 7, 1, ui->spinBox_V_close_N12_N10_1->value());
        break;
    case 41:
        downloadtoboard(7, 0, 1, ui->spinBox_V_End_Close_10_12_1->value());
        break;
    case 42:
        downloadtoboard(7, 1, 1, ui->spinBox_V_End_close_8_10_1->value());
        break;
    case 43:
        downloadtoboard(7, 2, 1, ui->spinBox_V_End_close_4_8_1->value());
        break;
    case 44:
        downloadtoboard(7, 3, 1, ui->spinBox_V_End_close_0_4_1->value());
        break;
    case 45:
        downloadtoboard(7, 4, 1, ui->spinBox_V_End_close_N4_0_1->value());
        break;
    case 46:
        downloadtoboard(7, 5, 1, ui->spinBox_V_End_close_N8_N4_1->value());
        break;
    case 47:
        downloadtoboard(7, 6, 1, ui->spinBox_V_End_close_N10_N8_1->value());
        break;
    case 48:
        downloadtoboard(7, 7, 1, ui->spinBox_V_End_close_N12_N10_1->value());
        break;
    }
}

void MainWindow::downloadpage3(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 2, ui->spinBox_V_start_12_10_2->value());
        break;
    case 2:
        downloadtoboard(1, 1, 2, ui->spinBox_V_start_8_10_2->value());
        break;
    case 3:
        downloadtoboard(1, 2, 2, ui->spinBox_V_start_4_8_2->value());
        break;
    case 4:
        downloadtoboard(1, 3, 2, ui->spinBox_V_start_0_4_2->value());
        break;
    case 5:
        downloadtoboard(1, 4, 2, ui->spinBox_V_start_N4_0_2->value());
        break;
    case 6:
        downloadtoboard(1, 5, 2, ui->spinBox_V_start_N8_N4_2->value());
        break;
    case 7:
        downloadtoboard(1, 6, 2, ui->spinBox_V_start_N10_N8_2->value());
        break;
    case 8:
        downloadtoboard(1, 7, 2, ui->spinBox_V_start_N12_N10_2->value());
        break;
    case 9:
        downloadtoboard(2, 0, 2, ui->spinBox_V_open_12_10_2->value());
        break;
    case 10:
        downloadtoboard(2, 1, 2, ui->spinBox_V_open_8_10_2->value());
        break;
    case 11:
        downloadtoboard(2, 2, 2, ui->spinBox_V_open_4_8_2->value());
        break;
    case 12:
        downloadtoboard(2, 3, 2, ui->spinBox_V_open_0_4_2->value());
        break;
    case 13:
        downloadtoboard(2, 4, 2, ui->spinBox_V_open_N4_0_2->value());
        break;
    case 14:
        downloadtoboard(2, 5, 2, ui->spinBox_V_open_N8_N4_2->value());
        break;
    case 15:
        downloadtoboard(2, 6, 2, ui->spinBox_V_open_N10_N8_2->value());
        break;
    case 16:
        downloadtoboard(2, 7, 2, ui->spinBox_V_open_N12_N10_2->value());
        break;
    case 17:
        downloadtoboard(3, 0, 2, ui->spinBox_V_end_12_10_2->value());
        break;
    case 18:
        downloadtoboard(3, 1, 2, ui->spinBox_V_end_8_10_2->value());
        break;
    case 19:
        downloadtoboard(3, 2, 2, ui->spinBox_V_end_4_8_2->value());
        break;
    case 20:
        downloadtoboard(3, 3, 2, ui->spinBox_V_end_0_4_2->value());
        break;
    case 21:
        downloadtoboard(3, 4, 2, ui->spinBox_V_end_N4_0_2->value());
        break;
    case 22:
        downloadtoboard(3, 5, 2, ui->spinBox_V_end_N8_N4_2->value());
        break;
    case 23:
        downloadtoboard(3, 6, 2, ui->spinBox_V_end_N10_N8_2->value());
        break;
    case 24:
        downloadtoboard(3, 7, 2, ui->spinBox_V_end_N12_N10_2->value());
        break;
    case 25:
        downloadtoboard(5, 0, 2, ui->spinBox_V_start_close_12_10_2->value());
        break;
    case 26:
        downloadtoboard(5, 1, 2, ui->spinBox_V_start_close_8_10_2->value());
        break;
    case 27:
        downloadtoboard(5, 2, 2, ui->spinBox_V_start_close_4_8_2->value());
        break;
    case 28:
        downloadtoboard(5, 3, 2, ui->spinBox_V_start_close_0_4_2->value());
        break;
    case 29:
        downloadtoboard(5, 4, 2, ui->spinBox_V_start_close_N4_0_2->value());
        break;
    case 30:
        downloadtoboard(5, 5, 2, ui->spinBox_V_start_close_N8_N4_2->value());
        break;
    case 31:
        downloadtoboard(5, 6, 2, ui->spinBox_V_start_close_N10_N8_2->value());
        break;
    case 32:
        downloadtoboard(5, 7, 2, ui->spinBox_V_start_close_N12_N10_2->value());
        break;
    case 33:
        downloadtoboard(6, 0, 2, ui->spinBox_V_close_10_12_2->value());
        break;
    case 34:
        downloadtoboard(6, 1, 2, ui->spinBox_V_close_8_10_2->value());
        break;
    case 35:
        downloadtoboard(6, 2, 2, ui->spinBox_V_close_4_8_2->value());
        break;
    case 36:
        downloadtoboard(6, 3, 2, ui->spinBox_V_close_0_4_2->value());
        break;
    case 37:
        downloadtoboard(6, 4, 2, ui->spinBox_V_close_N4_0_2->value());
        break;
    case 38:
        downloadtoboard(6, 5, 2, ui->spinBox_V_close_N8_N4_2->value());
        break;
    case 39:
        downloadtoboard(6, 6, 2, ui->spinBox_V_close_N10_N8_2->value());
        break;
    case 40:
        downloadtoboard(6, 7, 2, ui->spinBox_V_close_N12_N10_2->value());
        break;
    case 41:
        downloadtoboard(7, 0, 2, ui->spinBox_V_End_Close_10_12_2->value());
        break;
    case 42:
        downloadtoboard(7, 1, 2, ui->spinBox_V_End_close_8_10_2->value());
        break;
    case 43:
        downloadtoboard(7, 2, 2, ui->spinBox_V_End_close_4_8_2->value());
        break;
    case 44:
        downloadtoboard(7, 3, 2, ui->spinBox_V_End_close_0_4_2->value());
        break;
    case 45:
        downloadtoboard(7, 4, 2, ui->spinBox_V_End_close_N4_0_2->value());
        break;
    case 46:
        downloadtoboard(7, 5, 2, ui->spinBox_V_End_close_N8_N4_2->value());
        break;
    case 47:
        downloadtoboard(7, 6, 2, ui->spinBox_V_End_close_N10_N8_2->value());
        break;
    case 48:
        downloadtoboard(7, 7, 2, ui->spinBox_V_End_close_N12_N10_2->value());
        break;
    }
}


void MainWindow::downloadpage4(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 3, ui->spinBox_V_start_12_10_3->value());
        break;
    case 2:
        downloadtoboard(1, 1, 3, ui->spinBox_V_start_8_10_3->value());
        break;
    case 3:
        downloadtoboard(1, 2, 3, ui->spinBox_V_start_4_8_3->value());
        break;
    case 4:
        downloadtoboard(1, 3, 3, ui->spinBox_V_start_0_4_3->value());
        break;
    case 5:
        downloadtoboard(1, 4, 3, ui->spinBox_V_start_N4_0_3->value());
        break;
    case 6:
        downloadtoboard(1, 5, 3, ui->spinBox_V_start_N8_N4_3->value());
        break;
    case 7:
        downloadtoboard(1, 6, 3, ui->spinBox_V_start_N10_N8_3->value());
        break;
    case 8:
        downloadtoboard(1, 7, 3, ui->spinBox_V_start_N12_N10_3->value());
        break;
    case 9:
        downloadtoboard(2, 0, 3, ui->spinBox_V_open_12_10_3->value());
        break;
    case 10:
        downloadtoboard(2, 1, 3, ui->spinBox_V_open_8_10_3->value());
        break;
    case 11:
        downloadtoboard(2, 2, 3, ui->spinBox_V_open_4_8_3->value());
        break;
    case 12:
        downloadtoboard(2, 3, 3, ui->spinBox_V_open_0_4_3->value());
        break;
    case 13:
        downloadtoboard(2, 4, 3, ui->spinBox_V_open_N4_0_3->value());
        break;
    case 14:
        downloadtoboard(2, 5, 3, ui->spinBox_V_open_N8_N4_3->value());
        break;
    case 15:
        downloadtoboard(2, 6, 3, ui->spinBox_V_open_N10_N8_3->value());
        break;
    case 16:
        downloadtoboard(2, 7, 3, ui->spinBox_V_open_N12_N10_3->value());
        break;
    case 17:
        downloadtoboard(3, 0, 3, ui->spinBox_V_end_12_10_3->value());
        break;
    case 18:
        downloadtoboard(3, 1, 3, ui->spinBox_V_end_8_10_3->value());
        break;
    case 19:
        downloadtoboard(3, 2, 3, ui->spinBox_V_end_4_8_3->value());
        break;
    case 20:
        downloadtoboard(3, 3, 3, ui->spinBox_V_end_0_4_3->value());
        break;
    case 21:
        downloadtoboard(3, 4, 3, ui->spinBox_V_end_N4_0_3->value());
        break;
    case 22:
        downloadtoboard(3, 5, 3, ui->spinBox_V_end_N8_N4_3->value());
        break;
    case 23:
        downloadtoboard(3, 6, 3, ui->spinBox_V_end_N10_N8_3->value());
        break;
    case 24:
        downloadtoboard(3, 7, 3, ui->spinBox_V_end_N12_N10_3->value());
        break;
    case 25:
        downloadtoboard(5, 0, 3, ui->spinBox_V_start_close_12_10_3->value());
        break;
    case 26:
        downloadtoboard(5, 1, 3, ui->spinBox_V_start_close_8_10_3->value());
        break;
    case 27:
        downloadtoboard(5, 2, 3, ui->spinBox_V_start_close_4_8_3->value());
        break;
    case 28:
        downloadtoboard(5, 3, 3, ui->spinBox_V_start_close_0_4_3->value());
        break;
    case 29:
        downloadtoboard(5, 4, 3, ui->spinBox_V_start_close_N4_0_3->value());
        break;
    case 30:
        downloadtoboard(5, 5, 3, ui->spinBox_V_start_close_N8_N4_3->value());
        break;
    case 31:
        downloadtoboard(5, 6, 3, ui->spinBox_V_start_close_N10_N8_3->value());
        break;
    case 32:
        downloadtoboard(5, 7, 3, ui->spinBox_V_start_close_N12_N10_3->value());
        break;
    case 33:
        downloadtoboard(6, 0, 3, ui->spinBox_V_close_10_12_3->value());
        break;
    case 34:
        downloadtoboard(6, 1, 3, ui->spinBox_V_close_8_10_3->value());
        break;
    case 35:
        downloadtoboard(6, 2, 3, ui->spinBox_V_close_4_8_3->value());
        break;
    case 36:
        downloadtoboard(6, 3, 3, ui->spinBox_V_close_0_4_3->value());
        break;
    case 37:
        downloadtoboard(6, 4, 3, ui->spinBox_V_close_N4_0_3->value());
        break;
    case 38:
        downloadtoboard(6, 5, 3, ui->spinBox_V_close_N8_N4_3->value());
        break;
    case 39:
        downloadtoboard(6, 6, 3, ui->spinBox_V_close_N10_N8_3->value());
        break;
    case 40:
        downloadtoboard(6, 7, 3, ui->spinBox_V_close_N12_N10_3->value());
        break;
    case 41:
        downloadtoboard(7, 0, 3, ui->spinBox_V_End_Close_10_12_3->value());
        break;
    case 42:
        downloadtoboard(7, 1, 3, ui->spinBox_V_End_close_8_10_3->value());
        break;
    case 43:
        downloadtoboard(7, 2, 3, ui->spinBox_V_End_close_4_8_3->value());
        break;
    case 44:
        downloadtoboard(7, 3, 3, ui->spinBox_V_End_close_0_4_3->value());
        break;
    case 45:
        downloadtoboard(7, 4, 3, ui->spinBox_V_End_close_N4_0_3->value());
        break;
    case 46:
        downloadtoboard(7, 5, 3, ui->spinBox_V_End_close_N8_N4_3->value());
        break;
    case 47:
        downloadtoboard(7, 6, 3, ui->spinBox_V_End_close_N10_N8_3->value());
        break;
    case 48:
        downloadtoboard(7, 7, 3, ui->spinBox_V_End_close_N12_N10_3->value());
        break;
    }
}


void MainWindow::downloadpage5(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 4, ui->spinBox_V_start_12_10_4->value());
        break;
    case 2:
        downloadtoboard(1, 1, 4, ui->spinBox_V_start_8_10_4->value());
        break;
    case 3:
        downloadtoboard(1, 2, 4, ui->spinBox_V_start_4_8_4->value());
        break;
    case 4:
        downloadtoboard(1, 3, 4, ui->spinBox_V_start_0_4_4->value());
        break;
    case 5:
        downloadtoboard(1, 4, 4, ui->spinBox_V_start_N4_0_4->value());
        break;
    case 6:
        downloadtoboard(1, 5, 4, ui->spinBox_V_start_N8_N4_4->value());
        break;
    case 7:
        downloadtoboard(1, 6, 4, ui->spinBox_V_start_N10_N8_4->value());
        break;
    case 8:
        downloadtoboard(1, 7, 4, ui->spinBox_V_start_N12_N10_4->value());
        break;
    case 9:
        downloadtoboard(2, 0, 4, ui->spinBox_V_open_12_10_4->value());
        break;
    case 10:
        downloadtoboard(2, 1, 4, ui->spinBox_V_open_8_10_4->value());
        break;
    case 11:
        downloadtoboard(2, 2, 4, ui->spinBox_V_open_4_8_4->value());
        break;
    case 12:
        downloadtoboard(2, 3, 4, ui->spinBox_V_open_0_4_4->value());
        break;
    case 13:
        downloadtoboard(2, 4, 4, ui->spinBox_V_open_N4_0_4->value());
        break;
    case 14:
        downloadtoboard(2, 5, 4, ui->spinBox_V_open_N8_N4_4->value());
        break;
    case 15:
        downloadtoboard(2, 6, 4, ui->spinBox_V_open_N10_N8_4->value());
        break;
    case 16:
        downloadtoboard(2, 7, 4, ui->spinBox_V_open_N12_N10_4->value());
        break;
    case 17:
        downloadtoboard(3, 0, 4, ui->spinBox_V_end_12_10_4->value());
        break;
    case 18:
        downloadtoboard(3, 1, 4, ui->spinBox_V_end_8_10_4->value());
        break;
    case 19:
        downloadtoboard(3, 2, 4, ui->spinBox_V_end_4_8_4->value());
        break;
    case 20:
        downloadtoboard(3, 3, 4, ui->spinBox_V_end_0_4_4->value());
        break;
    case 21:
        downloadtoboard(3, 4, 4, ui->spinBox_V_end_N4_0_4->value());
        break;
    case 22:
        downloadtoboard(3, 5, 4, ui->spinBox_V_end_N8_N4_4->value());
        break;
    case 23:
        downloadtoboard(3, 6, 4, ui->spinBox_V_end_N10_N8_4->value());
        break;
    case 24:
        downloadtoboard(3, 7, 4, ui->spinBox_V_end_N12_N10_4->value());
        break;
    case 25:
        downloadtoboard(5, 0, 4, ui->spinBox_V_start_close_12_10_4->value());
        break;
    case 26:
        downloadtoboard(5, 1, 4, ui->spinBox_V_start_close_8_10_4->value());
        break;
    case 27:
        downloadtoboard(5, 2, 4, ui->spinBox_V_start_close_4_8_4->value());
        break;
    case 28:
        downloadtoboard(5, 3, 4, ui->spinBox_V_start_close_0_4_4->value());
        break;
    case 29:
        downloadtoboard(5, 4, 4, ui->spinBox_V_start_close_N4_0_4->value());
        break;
    case 30:
        downloadtoboard(5, 5, 4, ui->spinBox_V_start_close_N8_N4_4->value());
        break;
    case 31:
        downloadtoboard(5, 6, 4, ui->spinBox_V_start_close_N10_N8_4->value());
        break;
    case 32:
        downloadtoboard(5, 7, 4, ui->spinBox_V_start_close_N12_N10_4->value());
        break;
    case 33:
        downloadtoboard(6, 0, 4, ui->spinBox_V_close_10_12_4->value());
        break;
    case 34:
        downloadtoboard(6, 1, 4, ui->spinBox_V_close_8_10_4->value());
        break;
    case 35:
        downloadtoboard(6, 2, 4, ui->spinBox_V_close_4_8_4->value());
        break;
    case 36:
        downloadtoboard(6, 3, 4, ui->spinBox_V_close_0_4_4->value());
        break;
    case 37:
        downloadtoboard(6, 4, 4, ui->spinBox_V_close_N4_0_4->value());
        break;
    case 38:
        downloadtoboard(6, 5, 4, ui->spinBox_V_close_N8_N4_4->value());
        break;
    case 39:
        downloadtoboard(6, 6, 4, ui->spinBox_V_close_N10_N8_4->value());
        break;
    case 40:
        downloadtoboard(6, 7, 4, ui->spinBox_V_close_N12_N10_4->value());
        break;
    case 41:
        downloadtoboard(7, 0, 4, ui->spinBox_V_End_Close_10_12_4->value());
        break;
    case 42:
        downloadtoboard(7, 1, 4, ui->spinBox_V_End_close_8_10_4->value());
        break;
    case 43:
        downloadtoboard(7, 2, 4, ui->spinBox_V_End_close_4_8_4->value());
        break;
    case 44:
        downloadtoboard(7, 3, 4, ui->spinBox_V_End_close_0_4_4->value());
        break;
    case 45:
        downloadtoboard(7, 4, 4, ui->spinBox_V_End_close_N4_0_4->value());
        break;
    case 46:
        downloadtoboard(7, 5, 4, ui->spinBox_V_End_close_N8_N4_4->value());
        break;
    case 47:
        downloadtoboard(7, 6, 4, ui->spinBox_V_End_close_N10_N8_4->value());
        break;
    case 48:
        downloadtoboard(7, 7, 4, ui->spinBox_V_End_close_N12_N10_4->value());
        break;
    }
}



void MainWindow::downloadpage6(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 5, ui->spinBox_V_start_12_10_5->value());
        break;
    case 2:
        downloadtoboard(1, 1, 5, ui->spinBox_V_start_8_10_5->value());
        break;
    case 3:
        downloadtoboard(1, 2, 5, ui->spinBox_V_start_4_8_5->value());
        break;
    case 4:
        downloadtoboard(1, 3, 5, ui->spinBox_V_start_0_4_5->value());
        break;
    case 5:
        downloadtoboard(1, 4, 5, ui->spinBox_V_start_N4_0_5->value());
        break;
    case 6:
        downloadtoboard(1, 5, 5, ui->spinBox_V_start_N8_N4_5->value());
        break;
    case 7:
        downloadtoboard(1, 6, 5, ui->spinBox_V_start_N10_N8_5->value());
        break;
    case 8:
        downloadtoboard(1, 7, 5, ui->spinBox_V_start_N12_N10_5->value());
        break;
    case 9:
        downloadtoboard(2, 0, 5, ui->spinBox_V_open_12_10_5->value());
        break;
    case 10:
        downloadtoboard(2, 1, 5, ui->spinBox_V_open_8_10_5->value());
        break;
    case 11:
        downloadtoboard(2, 2, 5, ui->spinBox_V_open_4_8_5->value());
        break;
    case 12:
        downloadtoboard(2, 3, 5, ui->spinBox_V_open_0_4_5->value());
        break;
    case 13:
        downloadtoboard(2, 4, 5, ui->spinBox_V_open_N4_0_5->value());
        break;
    case 14:
        downloadtoboard(2, 5, 5, ui->spinBox_V_open_N8_N4_5->value());
        break;
    case 15:
        downloadtoboard(2, 6, 5, ui->spinBox_V_open_N10_N8_5->value());
        break;
    case 16:
        downloadtoboard(2, 7, 5, ui->spinBox_V_open_N12_N10_5->value());
        break;
    case 17:
        downloadtoboard(3, 0, 5, ui->spinBox_V_end_12_10_5->value());
        break;
    case 18:
        downloadtoboard(3, 1, 5, ui->spinBox_V_end_8_10_5->value());
        break;
    case 19:
        downloadtoboard(3, 2, 5, ui->spinBox_V_end_4_8_5->value());
        break;
    case 20:
        downloadtoboard(3, 3, 5, ui->spinBox_V_end_0_4_5->value());
        break;
    case 21:
        downloadtoboard(3, 4, 5, ui->spinBox_V_end_N4_0_5->value());
        break;
    case 22:
        downloadtoboard(3, 5, 5, ui->spinBox_V_end_N8_N4_5->value());
        break;
    case 23:
        downloadtoboard(3, 6, 5, ui->spinBox_V_end_N10_N8_5->value());
        break;
    case 24:
        downloadtoboard(3, 7, 5, ui->spinBox_V_end_N12_N10_5->value());
        break;
    case 25:
        downloadtoboard(5, 0, 5, ui->spinBox_V_start_close_12_10_5->value());
        break;
    case 26:
        downloadtoboard(5, 1, 5, ui->spinBox_V_start_close_8_10_5->value());
        break;
    case 27:
        downloadtoboard(5, 2, 5, ui->spinBox_V_start_close_4_8_5->value());
        break;
    case 28:
        downloadtoboard(5, 3, 5, ui->spinBox_V_start_close_0_4_5->value());
        break;
    case 29:
        downloadtoboard(5, 4, 5, ui->spinBox_V_start_close_N4_0_5->value());
        break;
    case 30:
        downloadtoboard(5, 5, 5, ui->spinBox_V_start_close_N8_N4_5->value());
        break;
    case 31:
        downloadtoboard(5, 6, 5, ui->spinBox_V_start_close_N10_N8_5->value());
        break;
    case 32:
        downloadtoboard(5, 7, 5, ui->spinBox_V_start_close_N12_N10_5->value());
        break;
    case 33:
        downloadtoboard(6, 0, 5, ui->spinBox_V_close_10_12_5->value());
        break;
    case 34:
        downloadtoboard(6, 1, 5, ui->spinBox_V_close_8_10_5->value());
        break;
    case 35:
        downloadtoboard(6, 2, 5, ui->spinBox_V_close_4_8_5->value());
        break;
    case 36:
        downloadtoboard(6, 3, 5, ui->spinBox_V_close_0_4_5->value());
        break;
    case 37:
        downloadtoboard(6, 4, 5, ui->spinBox_V_close_N4_0_5->value());
        break;
    case 38:
        downloadtoboard(6, 5, 5, ui->spinBox_V_close_N8_N4_5->value());
        break;
    case 39:
        downloadtoboard(6, 6, 5, ui->spinBox_V_close_N10_N8_5->value());
        break;
    case 40:
        downloadtoboard(6, 7, 5, ui->spinBox_V_close_N12_N10_5->value());
        break;
    case 41:
        downloadtoboard(7, 0, 5, ui->spinBox_V_End_Close_10_12_5->value());
        break;
    case 42:
        downloadtoboard(7, 1, 5, ui->spinBox_V_End_close_8_10_5->value());
        break;
    case 43:
        downloadtoboard(7, 2, 5, ui->spinBox_V_End_close_4_8_5->value());
        break;
    case 44:
        downloadtoboard(7, 3, 5, ui->spinBox_V_End_close_0_4_5->value());
        break;
    case 45:
        downloadtoboard(7, 4, 5, ui->spinBox_V_End_close_N4_0_5->value());
        break;
    case 46:
        downloadtoboard(7, 5, 5, ui->spinBox_V_End_close_N8_N4_5->value());
        break;
    case 47:
        downloadtoboard(7, 6, 5, ui->spinBox_V_End_close_N10_N8_5->value());
        break;
    case 48:
        downloadtoboard(7, 7, 5, ui->spinBox_V_End_close_N12_N10_5->value());
        break;
    }
}



void MainWindow::downloadpage7(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 6, ui->spinBox_V_start_12_10_6->value());
        break;
    case 2:
        downloadtoboard(1, 1, 6, ui->spinBox_V_start_8_10_6->value());
        break;
    case 3:
        downloadtoboard(1, 2, 6, ui->spinBox_V_start_4_8_6->value());
        break;
    case 4:
        downloadtoboard(1, 3, 6, ui->spinBox_V_start_0_4_6->value());
        break;
    case 5:
        downloadtoboard(1, 4, 6, ui->spinBox_V_start_N4_0_6->value());
        break;
    case 6:
        downloadtoboard(1, 5, 6, ui->spinBox_V_start_N8_N4_6->value());
        break;
    case 7:
        downloadtoboard(1, 6, 6, ui->spinBox_V_start_N10_N8_6->value());
        break;
    case 8:
        downloadtoboard(1, 7, 6, ui->spinBox_V_start_N12_N10_6->value());
        break;
    case 9:
        downloadtoboard(2, 0, 6, ui->spinBox_V_open_12_10_6->value());
        break;
    case 10:
        downloadtoboard(2, 1, 6, ui->spinBox_V_open_8_10_6->value());
        break;
    case 11:
        downloadtoboard(2, 2, 6, ui->spinBox_V_open_4_8_6->value());
        break;
    case 12:
        downloadtoboard(2, 3, 6, ui->spinBox_V_open_0_4_6->value());
        break;
    case 13:
        downloadtoboard(2, 4, 6, ui->spinBox_V_open_N4_0_6->value());
        break;
    case 14:
        downloadtoboard(2, 5, 6, ui->spinBox_V_open_N8_N4_6->value());
        break;
    case 15:
        downloadtoboard(2, 6, 6, ui->spinBox_V_open_N10_N8_6->value());
        break;
    case 16:
        downloadtoboard(2, 7, 6, ui->spinBox_V_open_N12_N10_6->value());
        break;
    case 17:
        downloadtoboard(3, 0, 6, ui->spinBox_V_end_12_10_6->value());
        break;
    case 18:
        downloadtoboard(3, 1, 6, ui->spinBox_V_end_8_10_6->value());
        break;
    case 19:
        downloadtoboard(3, 2, 6, ui->spinBox_V_end_4_8_6->value());
        break;
    case 20:
        downloadtoboard(3, 3, 6, ui->spinBox_V_end_0_4_6->value());
        break;
    case 21:
        downloadtoboard(3, 4, 6, ui->spinBox_V_end_N4_0_6->value());
        break;
    case 22:
        downloadtoboard(3, 5, 6, ui->spinBox_V_end_N8_N4_6->value());
        break;
    case 23:
        downloadtoboard(3, 6, 6, ui->spinBox_V_end_N10_N8_6->value());
        break;
    case 24:
        downloadtoboard(3, 7, 6, ui->spinBox_V_end_N12_N10_6->value());
        break;
    case 25:
        downloadtoboard(5, 0, 6, ui->spinBox_V_start_close_12_10_6->value());
        break;
    case 26:
        downloadtoboard(5, 1, 6, ui->spinBox_V_start_close_8_10_6->value());
        break;
    case 27:
        downloadtoboard(5, 2, 6, ui->spinBox_V_start_close_4_8_6->value());
        break;
    case 28:
        downloadtoboard(5, 3, 6, ui->spinBox_V_start_close_0_4_6->value());
        break;
    case 29:
        downloadtoboard(5, 4, 6, ui->spinBox_V_start_close_N4_0_6->value());
        break;
    case 30:
        downloadtoboard(5, 5, 6, ui->spinBox_V_start_close_N8_N4_6->value());
        break;
    case 31:
        downloadtoboard(5, 6, 6, ui->spinBox_V_start_close_N10_N8_6->value());
        break;
    case 32:
        downloadtoboard(5, 7, 6, ui->spinBox_V_start_close_N12_N10_6->value());
        break;
    case 33:
        downloadtoboard(6, 0, 6, ui->spinBox_V_close_10_12_6->value());
        break;
    case 34:
        downloadtoboard(6, 1, 6, ui->spinBox_V_close_8_10_6->value());
        break;
    case 35:
        downloadtoboard(6, 2, 6, ui->spinBox_V_close_4_8_6->value());
        break;
    case 36:
        downloadtoboard(6, 3, 6, ui->spinBox_V_close_0_4_6->value());
        break;
    case 37:
        downloadtoboard(6, 4, 6, ui->spinBox_V_close_N4_0_6->value());
        break;
    case 38:
        downloadtoboard(6, 5, 6, ui->spinBox_V_close_N8_N4_6->value());
        break;
    case 39:
        downloadtoboard(6, 6, 6, ui->spinBox_V_close_N10_N8_6->value());
        break;
    case 40:
        downloadtoboard(6, 7, 6, ui->spinBox_V_close_N12_N10_6->value());
        break;
    case 41:
        downloadtoboard(7, 0, 6, ui->spinBox_V_End_Close_10_12_6->value());
        break;
    case 42:
        downloadtoboard(7, 1, 6, ui->spinBox_V_End_close_8_10_6->value());
        break;
    case 43:
        downloadtoboard(7, 2, 6, ui->spinBox_V_End_close_4_8_6->value());
        break;
    case 44:
        downloadtoboard(7, 3, 6, ui->spinBox_V_End_close_0_4_6->value());
        break;
    case 45:
        downloadtoboard(7, 4, 6, ui->spinBox_V_End_close_N4_0_6->value());
        break;
    case 46:
        downloadtoboard(7, 5, 6, ui->spinBox_V_End_close_N8_N4_6->value());
        break;
    case 47:
        downloadtoboard(7, 6, 6, ui->spinBox_V_End_close_N10_N8_6->value());
        break;
    case 48:
        downloadtoboard(7, 7, 6, ui->spinBox_V_End_close_N12_N10_6->value());
        break;
    }
}


void MainWindow::downloadpage8(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        downloadtoboard(1, 0, 7, ui->spinBox_V_start_12_10_7->value());
        break;
    case 2:
        downloadtoboard(1, 1, 7, ui->spinBox_V_start_8_10_7->value());
        break;
    case 3:
        downloadtoboard(1, 2, 7, ui->spinBox_V_start_4_8_7->value());
        break;
    case 4:
        downloadtoboard(1, 3, 7, ui->spinBox_V_start_0_4_7->value());
        break;
    case 5:
        downloadtoboard(1, 4, 7, ui->spinBox_V_start_N4_0_7->value());
        break;
    case 6:
        downloadtoboard(1, 5, 7, ui->spinBox_V_start_N8_N4_7->value());
        break;
    case 7:
        downloadtoboard(1, 6, 7, ui->spinBox_V_start_N10_N8_7->value());
        break;
    case 8:
        downloadtoboard(1, 7, 7, ui->spinBox_V_start_N12_N10_7->value());
        break;
    case 9:
        downloadtoboard(2, 0, 7, ui->spinBox_V_open_12_10_7->value());
        break;
    case 10:
        downloadtoboard(2, 1, 7, ui->spinBox_V_open_8_10_7->value());
        break;
    case 11:
        downloadtoboard(2, 2, 7, ui->spinBox_V_open_4_8_7->value());
        break;
    case 12:
        downloadtoboard(2, 3, 7, ui->spinBox_V_open_0_4_7->value());
        break;
    case 13:
        downloadtoboard(2, 4, 7, ui->spinBox_V_open_N4_0_7->value());
        break;
    case 14:
        downloadtoboard(2, 5, 7, ui->spinBox_V_open_N8_N4_7->value());
        break;
    case 15:
        downloadtoboard(2, 6, 7, ui->spinBox_V_open_N10_N8_7->value());
        break;
    case 16:
        downloadtoboard(2, 7, 7, ui->spinBox_V_open_N12_N10_7->value());
        break;
    case 17:
        downloadtoboard(3, 0, 7, ui->spinBox_V_end_12_10_7->value());
        break;
    case 18:
        downloadtoboard(3, 1, 7, ui->spinBox_V_end_8_10_7->value());
        break;
    case 19:
        downloadtoboard(3, 2, 7, ui->spinBox_V_end_4_8_7->value());
        break;
    case 20:
        downloadtoboard(3, 3, 7, ui->spinBox_V_end_0_4_7->value());
        break;
    case 21:
        downloadtoboard(3, 4, 7, ui->spinBox_V_end_N4_0_7->value());
        break;
    case 22:
        downloadtoboard(3, 5, 7, ui->spinBox_V_end_N8_N4_7->value());
        break;
    case 23:
        downloadtoboard(3, 6, 7, ui->spinBox_V_end_N10_N8_7->value());
        break;
    case 24:
        downloadtoboard(3, 7, 7, ui->spinBox_V_end_N12_N10_7->value());
        break;
    case 25:
        downloadtoboard(5, 0, 7, ui->spinBox_V_start_close_12_10_7->value());
        break;
    case 26:
        downloadtoboard(5, 1, 7, ui->spinBox_V_start_close_8_10_7->value());
        break;
    case 27:
        downloadtoboard(5, 2, 7, ui->spinBox_V_start_close_4_8_7->value());
        break;
    case 28:
        downloadtoboard(5, 3, 7, ui->spinBox_V_start_close_0_4_7->value());
        break;
    case 29:
        downloadtoboard(5, 4, 7, ui->spinBox_V_start_close_N4_0_7->value());
        break;
    case 30:
        downloadtoboard(5, 5, 7, ui->spinBox_V_start_close_N8_N4_7->value());
        break;
    case 31:
        downloadtoboard(5, 6, 7, ui->spinBox_V_start_close_N10_N8_7->value());
        break;
    case 32:
        downloadtoboard(5, 7, 7, ui->spinBox_V_start_close_N12_N10_7->value());
        break;
    case 33:
        downloadtoboard(6, 0, 7, ui->spinBox_V_close_10_12_7->value());
        break;
    case 34:
        downloadtoboard(6, 1, 7, ui->spinBox_V_close_8_10_7->value());
        break;
    case 35:
        downloadtoboard(6, 2, 7, ui->spinBox_V_close_4_8_7->value());
        break;
    case 36:
        downloadtoboard(6, 3, 7, ui->spinBox_V_close_0_4_7->value());
        break;
    case 37:
        downloadtoboard(6, 4, 7, ui->spinBox_V_close_N4_0_7->value());
        break;
    case 38:
        downloadtoboard(6, 5, 7, ui->spinBox_V_close_N8_N4_7->value());
        break;
    case 39:
        downloadtoboard(6, 6, 7, ui->spinBox_V_close_N10_N8_7->value());
        break;
    case 40:
        downloadtoboard(6, 7, 7, ui->spinBox_V_close_N12_N10_7->value());
        break;
    case 41:
        downloadtoboard(7, 0, 7, ui->spinBox_V_End_Close_10_12_7->value());
        break;
    case 42:
        downloadtoboard(7, 1, 7, ui->spinBox_V_End_close_8_10_7->value());
        break;
    case 43:
        downloadtoboard(7, 2, 7, ui->spinBox_V_End_close_4_8_7->value());
        break;
    case 44:
        downloadtoboard(7, 3, 7, ui->spinBox_V_End_close_0_4_7->value());
        break;
    case 45:
        downloadtoboard(7, 4, 7, ui->spinBox_V_End_close_N4_0_7->value());
        break;
    case 46:
        downloadtoboard(7, 5, 7, ui->spinBox_V_End_close_N8_N4_7->value());
        break;
    case 47:
        downloadtoboard(7, 6, 7, ui->spinBox_V_End_close_N10_N8_7->value());
        break;
    case 48:
        downloadtoboard(7, 7, 7, ui->spinBox_V_End_close_N12_N10_7->value());
        break;
    }

}

void MainWindow::downloadpage_pitch_test_Unlatch_Time(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        Download_Test_Page_to_Board(8, 0, 8, ui->spinBox_Unlatch_Time_12->value());
        break;
    case 2:
        Download_Test_Page_to_Board(8, 1, 8, ui->spinBox_Unlatch_Time_9to12->value());
        break;
    case 3:
        Download_Test_Page_to_Board(8, 2, 8, ui->spinBox_Unlatch_Time_5to9->value());
        break;
    case 4:
        Download_Test_Page_to_Board(8, 3, 8, ui->spinBox_Unlatch_Time_0to5->value());
        break;
    case 5:
        Download_Test_Page_to_Board(8, 4, 8, ui->spinBox_Unlatch_Time_N5toN0->value());
        break;
    case 6:
        Download_Test_Page_to_Board(8, 5, 8, ui->spinBox_Unlatch_Time_N9toN5->value());
        break;
    case 7:
        Download_Test_Page_to_Board(8, 6, 8, ui->spinBox_Unlatch_Time_N12toN9->value());
        break;
    case 8:
        Download_Test_Page_to_Board(8, 7, 8, ui->spinBox_Unlatch_Time_N12->value());
        break;
    default:
        break;
    }
}


void MainWindow::downloadpage_nose_test_Unlatch_Time(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        Download_Test_Page_to_Board(8, 0, 9, ui->spinBox_Unlatch_Time_Nose_12->value());
        break;
    case 2:
        Download_Test_Page_to_Board(8, 1, 9, ui->spinBox_Unlatch_Time_Nose_9to12->value());
        break;
    case 3:
        Download_Test_Page_to_Board(8, 2, 9, ui->spinBox_Unlatch_Time_Nose_5to9->value());
        break;
    case 4:
        Download_Test_Page_to_Board(8, 3, 9, ui->spinBox_Unlatch_Time_Nose_0to5->value());
        break;
    case 5:
        Download_Test_Page_to_Board(8, 4, 9, ui->spinBox_Unlatch_Time_Nose_N5toN0->value());
        break;
    case 6:
        Download_Test_Page_to_Board(8, 5, 9, ui->spinBox_Unlatch_Time_Nose_N9toN5->value());
        break;
    case 7:
        Download_Test_Page_to_Board(8, 6, 9, ui->spinBox_Unlatch_Time_Nose_N12toN9->value());
        break;
    case 8:
        Download_Test_Page_to_Board(8, 7, 9, ui->spinBox_Unlatch_Time_Nose_N12->value());
        break;
    default:
        break;
    }
}



void MainWindow::downloadpage_pitch_test(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        Download_Test_Page_to_Board(1, 0, 8, ui->spinBox_V_start_12->value());
        break;
    case 2:
        Download_Test_Page_to_Board(1, 1, 8, ui->spinBox_V_start_10to12->value());
        break;
    case 3:
        Download_Test_Page_to_Board(1, 2, 8, ui->spinBox_V_start_8to10->value());
        break;
    case 4:
        Download_Test_Page_to_Board(1, 3, 8, ui->spinBox_V_start_N8to8->value());
        break;
    case 5:
        Download_Test_Page_to_Board(1, 4, 8, ui->spinBox_V_start_N10toN8->value());
        break;
    case 6:
        Download_Test_Page_to_Board(1, 5, 8, ui->spinBox_V_start_N12toN10->value());
        break;
    case 7:
        Download_Test_Page_to_Board(1, 6, 8, ui->spinBox_V_start_N12->value());
        break;
    case 9:
        Download_Test_Page_to_Board(2, 0, 8, ui->spinBox_V_open_12->value());
        break;
    case 10:
        Download_Test_Page_to_Board(2, 1, 8, ui->spinBox_V_open_10to12->value());
        break;
    case 11:
        Download_Test_Page_to_Board(2, 2, 8, ui->spinBox_V_open_8to10->value());
        break;
    case 12:
        Download_Test_Page_to_Board(2, 3, 8, ui->spinBox_V_open_N8to8->value());
        break;
    case 13:
        Download_Test_Page_to_Board(2, 4, 8, ui->spinBox_V_open_N10toN8->value());
        break;
    case 14:
        Download_Test_Page_to_Board(2, 5, 8, ui->spinBox_V_open_N12toN10->value());
        break;
    case 15:
        Download_Test_Page_to_Board(2, 6, 8, ui->spinBox_V_open_N12->value());
        break;

    case 17:
        Download_Test_Page_to_Board(3, 0, 8, ui->spinBox_V_end_12->value());
        break;
    case 18:
        Download_Test_Page_to_Board(3, 1, 8, ui->spinBox_V_end_10to12->value());
        break;
    case 19:
        Download_Test_Page_to_Board(3, 2, 8, ui->spinBox_V_end_8to10->value());
        break;
    case 20:
        Download_Test_Page_to_Board(3, 3, 8, ui->spinBox_V_end_N8to8->value());
        break;
    case 21:
        Download_Test_Page_to_Board(3, 4, 8, ui->spinBox_V_end_N10toN8->value());
        break;
    case 22:
        Download_Test_Page_to_Board(3, 5, 8, ui->spinBox_V_end_N12toN10->value());
        break;
    case 23:
        Download_Test_Page_to_Board(3, 6, 8, ui->spinBox_V_end_N12->value());
        break;

    case 25:
        Download_Test_Page_to_Board(5, 0, 8, ui->spinBox_V_start_close_12->value());
        break;
    case 26:
        Download_Test_Page_to_Board(5, 1, 8, ui->spinBox_V_start_close_10to12->value());
        break;
    case 27:
        Download_Test_Page_to_Board(5, 2, 8, ui->spinBox_V_start_close_8to10->value());
        break;
    case 28:
        Download_Test_Page_to_Board(5, 3, 8, ui->spinBox_V_start_close_N8to8->value());
        break;
    case 29:
        Download_Test_Page_to_Board(5, 4, 8, ui->spinBox_V_start_close_N10toN8->value());
        break;
    case 30:
        Download_Test_Page_to_Board(5, 5, 8, ui->spinBox_V_start_close_N12toN10->value());
        break;
    case 31:
        Download_Test_Page_to_Board(5, 6, 8, ui->spinBox_V_start_close_N12->value());
        break;

    case 33:
        Download_Test_Page_to_Board(6, 0, 8, ui->spinBox_V_close_12->value());
        break;
    case 34:
        Download_Test_Page_to_Board(6, 1, 8, ui->spinBox_V_close_10to12->value());
        break;
    case 35:
        Download_Test_Page_to_Board(6, 2, 8, ui->spinBox_V_close_8to10->value());
        break;
    case 36:
        Download_Test_Page_to_Board(6, 3, 8, ui->spinBox_V_close_N8to8->value());
        break;
    case 37:
        Download_Test_Page_to_Board(6, 4, 8, ui->spinBox_V_close_N10toN8->value());
        break;
    case 38:
        Download_Test_Page_to_Board(6, 5, 8, ui->spinBox_V_close_N12toN10->value());
        break;
    case 39:
        Download_Test_Page_to_Board(6, 6, 8, ui->spinBox_V_close_N12->value());
        break;

    case 41:
        Download_Test_Page_to_Board(7, 0, 8, ui->spinBox_V_End_Close_12->value());
        break;
    case 42:
        Download_Test_Page_to_Board(7, 1, 8, ui->spinBox_V_End_close_10to12->value());
        break;
    case 43:
        Download_Test_Page_to_Board(7, 2, 8, ui->spinBox_V_End_close_8to10->value());
        break;
    case 44:
        Download_Test_Page_to_Board(7, 3, 8, ui->spinBox_V_End_close_N8to8->value());
        break;
    case 45:
        Download_Test_Page_to_Board(7, 4, 8, ui->spinBox_V_End_close_N10toN8->value());
        break;
    case 46:
        Download_Test_Page_to_Board(7, 5, 8, ui->spinBox_V_End_close_N12toN10->value());
        break;
    case 47:
        Download_Test_Page_to_Board(7, 6, 8, ui->spinBox_V_End_close_N12->value());
        break;
    default :
         break;
    }

}


void MainWindow::downloadpage_nose_test(int itemindex)
{
    switch (itemindex)
    {
    case 1:
        Download_Test_Page_to_Board(1, 0, 9, ui->spinBox_V_start_Nose_12->value());
        break;
    case 2:
        Download_Test_Page_to_Board(1, 1, 9, ui->spinBox_V_start_Nose_10to12->value());
        break;
    case 3:
        Download_Test_Page_to_Board(1, 2, 9, ui->spinBox_V_start_Nose_8to10->value());
        break;
    case 4:
        Download_Test_Page_to_Board(1, 3, 9, ui->spinBox_V_start_Nose_N8to8->value());
        break;
    case 5:
        Download_Test_Page_to_Board(1, 4, 9, ui->spinBox_V_start_Nose_N10toN8->value());
        break;
    case 6:
        Download_Test_Page_to_Board(1, 5, 9, ui->spinBox_V_start_Nose_N12toN10->value());
        break;
    case 7:
        Download_Test_Page_to_Board(1, 6, 9, ui->spinBox_V_start_Nose_N12->value());
        break;
    case 8:
        Download_Test_Page_to_Board(1, 7, 9, ui->spinBox_V_start_Nose_N12_2->value());
        break;
    case 9:
        Download_Test_Page_to_Board(2, 0, 9, ui->spinBox_V_open_Nose_12->value());
        break;
    case 10:
        Download_Test_Page_to_Board(2, 1, 9, ui->spinBox_V_open_Nose_10to12->value());
        break;
    case 11:
        Download_Test_Page_to_Board(2, 2, 9, ui->spinBox_V_open_Nose_8to10->value());
        break;
    case 12:
        Download_Test_Page_to_Board(2, 3, 9, ui->spinBox_V_open_Nose_N8to8->value());
        break;
    case 13:
        Download_Test_Page_to_Board(2, 4, 9, ui->spinBox_V_open_Nose_N10toN8->value());
        break;
    case 14:
        Download_Test_Page_to_Board(2, 5, 9, ui->spinBox_V_open_Nose_N12toN10->value());
        break;
    case 15:
        Download_Test_Page_to_Board(2, 6, 9, ui->spinBox_V_open_Nose_N12->value());
        break;
    case 16:
        Download_Test_Page_to_Board(2, 7, 9, ui->spinBox_V_open_Nose_N12_2->value());
        break;
    case 17:
        Download_Test_Page_to_Board(3, 0, 9, ui->spinBox_V_end_Nose_12->value());
        break;
    case 18:
        Download_Test_Page_to_Board(3, 1, 9, ui->spinBox_V_end_Nose_10to12->value());
        break;
    case 19:
        Download_Test_Page_to_Board(3, 2, 9, ui->spinBox_V_end_Nose_8to10->value());
        break;
    case 20:
        Download_Test_Page_to_Board(3, 3, 9, ui->spinBox_V_end_Nose_N8to8->value());
        break;
    case 21:
        Download_Test_Page_to_Board(3, 4, 9, ui->spinBox_V_end_Nose_N10toN8->value());
        break;
    case 22:
        Download_Test_Page_to_Board(3, 5, 9, ui->spinBox_V_end_Nose_N12toN10->value());
        break;
    case 23:
        Download_Test_Page_to_Board(3, 6, 9, ui->spinBox_V_end_Nose_N12->value());
        break;
    case 24:
        Download_Test_Page_to_Board(3, 7, 9, ui->spinBox_V_end_Nose_N12_2->value());
        break;
    case 25:
        Download_Test_Page_to_Board(5, 0, 9, ui->spinBox_V_start_Nose_close_12->value());
        break;
    case 26:
        Download_Test_Page_to_Board(5, 1, 9, ui->spinBox_V_start_Nose_close_10to12->value());
        break;
    case 27:
        Download_Test_Page_to_Board(5, 2, 9, ui->spinBox_V_start_Nose_close_8to10->value());
        break;
    case 28:
        Download_Test_Page_to_Board(5, 3, 9, ui->spinBox_V_start_Nose_close_N8to8->value());
        break;
    case 29:
        Download_Test_Page_to_Board(5, 4, 9, ui->spinBox_V_start_Nose_close_N10toN8->value());
        break;
    case 30:
        Download_Test_Page_to_Board(5, 5, 9, ui->spinBox_V_start_Nose_close_N12toN10->value());
        break;
    case 31:
        Download_Test_Page_to_Board(5, 6, 9, ui->spinBox_V_start_Nose_close_N12->value());
        break;
    case 32:
        Download_Test_Page_to_Board(5, 7, 9, ui->spinBox_V_start_Nose_close_N12_2->value());
        break;
    case 33:
        Download_Test_Page_to_Board(6, 0, 9, ui->spinBox_V_close_Nose_12->value());
        break;
    case 34:
        Download_Test_Page_to_Board(6, 1, 9, ui->spinBox_V_close_Nose_10to12->value());
        break;
    case 35:
        Download_Test_Page_to_Board(6, 2, 9, ui->spinBox_V_close_Nose_8to10->value());
        break;
    case 36:
        Download_Test_Page_to_Board(6, 3, 9, ui->spinBox_V_close_Nose_N8to8->value());
        break;
    case 37:
        Download_Test_Page_to_Board(6, 4, 9, ui->spinBox_V_close_Nose_N10toN8->value());
        break;
    case 38:
        Download_Test_Page_to_Board(6, 5, 9, ui->spinBox_V_close_Nose_N12toN10->value());
        break;
    case 39:
        Download_Test_Page_to_Board(6, 6, 9, ui->spinBox_V_close_Nose_N12->value());
        break;
    case 40:
        Download_Test_Page_to_Board(6, 7, 9, ui->spinBox_V_close_Nose_N12_2->value());
        break;
    case 41:
        Download_Test_Page_to_Board(7, 0, 9, ui->spinBox_V_End_Close_Nose_12->value());
        break;
    case 42:
        Download_Test_Page_to_Board(7, 1, 9, ui->spinBox_V_End_Close_Nose_10to12->value());
        break;
    case 43:
        Download_Test_Page_to_Board(7, 2, 9, ui->spinBox_V_End_Close_Nose_8to10->value());
        break;
    case 44:
        Download_Test_Page_to_Board(7, 3, 9, ui->spinBox_V_End_Close_Nose_N8to8->value());
        break;
    case 45:
        Download_Test_Page_to_Board(7, 4, 9, ui->spinBox_V_End_Close_Nose_N10toN8->value());
        break;
    case 46:
        Download_Test_Page_to_Board(7, 5, 9, ui->spinBox_V_End_Close_Nose_N12toN10->value());
        break;
    case 47:
        Download_Test_Page_to_Board(7, 6, 9, ui->spinBox_V_End_Close_Nose_N12->value());
        break;
    case 48:
        Download_Test_Page_to_Board(7, 7, 9, ui->spinBox_V_End_Close_Nose_N12_2->value());
        break;
    default :
         break;
    }

}



void MainWindow::readINISetting(void)
{
    QSettings setting("IGLS2LCD.ini","setting");
//    setting.beginGroup("Normal_Setting:");
//    m_Use_Virtual_Keyboard = setting.value("Use Virtual Keyboard").toBool();
 //   setting.endGroup();
    setting.beginGroup("V_Start_Open_N12_To_N10");
    ui->spinBox_V_start_12_10->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_N12_To_N10");
    ui->spinBox_V_open_12_10->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_N12_To_N10");
    ui->spinBox_V_end_12_10->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_N12_To_N10");
    ui->spinBox_V_start_close_12_10->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_N12_To_N10");
    ui->spinBox_V_close_10_12->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_N12_To_N10");
    ui->spinBox_V_End_Close_10_12->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Open_N10_To_N8");
    ui->spinBox_V_start_12_10_1->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_1->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_1->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_1->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_1->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_1->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_1->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_1->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_N10_To_N8");
    ui->spinBox_V_open_12_10_1->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_1->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_1->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_1->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_1->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_1->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_1->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_1->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_N10_To_N8");
    ui->spinBox_V_end_12_10_1->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_1->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_1->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_1->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_1->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_1->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_1->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_1->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_N10_To_N8");
    ui->spinBox_V_start_close_12_10_1->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_1->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_1->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_1->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_1->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_1->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_1->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_1->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_N10_To_N8");
    ui->spinBox_V_close_10_12_1->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_1->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_1->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_1->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_1->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_1->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_1->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_1->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_N10_To_N8");
    ui->spinBox_V_End_Close_10_12_1->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_1->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_1->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_1->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_1->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_1->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_1->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_1->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Open_N8_To_N5");
    ui->spinBox_V_start_12_10_2->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_2->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_2->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_2->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_2->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_2->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_2->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_2->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_N8_To_N5");
    ui->spinBox_V_open_12_10_2->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_2->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_2->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_2->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_2->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_2->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_2->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_2->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_N8_To_N5");
    ui->spinBox_V_end_12_10_2->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_2->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_2->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_2->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_2->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_2->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_2->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_2->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_N8_To_N5");
    ui->spinBox_V_start_close_12_10_2->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_2->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_2->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_2->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_2->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_2->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_2->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_2->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_N8_To_N5");
    ui->spinBox_V_close_10_12_2->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_2->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_2->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_2->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_2->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_2->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_2->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_2->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_N8_To_N5");
    ui->spinBox_V_End_Close_10_12_2->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_2->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_2->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_2->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_2->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_2->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_2->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_2->setValue( setting.value("-10").toInt());
    setting.endGroup();

    setting.beginGroup("V_Start_Open_N5_To_0");
    ui->spinBox_V_start_12_10_3->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_3->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_3->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_3->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_3->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_3->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_3->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_3->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_N5_To_0");
    ui->spinBox_V_open_12_10_3->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_3->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_3->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_3->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_3->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_3->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_3->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_3->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_N5_To_0");
    ui->spinBox_V_end_12_10_3->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_3->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_3->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_3->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_3->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_3->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_3->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_3->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_N5_To_0");
    ui->spinBox_V_start_close_12_10_3->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_3->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_3->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_3->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_3->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_3->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_3->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_3->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_N5_To_0");
    ui->spinBox_V_close_10_12_3->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_3->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_3->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_3->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_3->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_3->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_3->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_3->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_N5_To_0");
    ui->spinBox_V_End_Close_10_12_3->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_3->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_3->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_3->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_3->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_3->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_3->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_3->setValue( setting.value("-10").toInt());
    setting.endGroup();

    setting.beginGroup("V_Start_Open_0_To_5");
    ui->spinBox_V_start_12_10_4->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_4->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_4->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_4->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_4->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_4->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_0_To_5");
    ui->spinBox_V_open_12_10_4->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_4->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_4->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_4->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_4->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_4->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_0_To_5");
    ui->spinBox_V_end_12_10_4->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_4->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_4->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_4->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_4->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_4->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_0_To_5");
    ui->spinBox_V_start_close_12_10_4->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_4->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_4->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_4->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_4->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_4->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_0_To_5");
    ui->spinBox_V_close_10_12_4->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_4->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_4->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_4->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_4->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_4->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_0_To_5");
    ui->spinBox_V_End_Close_10_12_4->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_4->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_4->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_4->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_4->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_4->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_4->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_4->setValue( setting.value("-10").toInt());
    setting.endGroup();

    setting.beginGroup("V_Start_Open_5_To_8");
    ui->spinBox_V_start_12_10_5->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_5->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_5->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_5->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_5->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_5->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_5->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_5->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_5_To_8");
    ui->spinBox_V_open_12_10_5->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_5->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_5->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_5->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_5->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_5->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_5->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_5->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_5_To_8");
    ui->spinBox_V_end_12_10_5->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_5->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_5->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_5->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_5->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_5->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_5->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_5->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_5_To_8");
    ui->spinBox_V_start_close_12_10_5->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_5->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_5->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_5->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_5->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_5->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_5->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_5->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_5_To_8");
    ui->spinBox_V_close_10_12_5->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_5->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_5->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_5->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_5->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_5->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_5->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_5->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_5_To_8");
    ui->spinBox_V_End_Close_10_12_5->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_5->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_5->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_5->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_5->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_5->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_5->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_5->setValue( setting.value("-10").toInt());
    setting.endGroup();

    setting.beginGroup("V_Start_Open_8_To_10");
    ui->spinBox_V_start_12_10_6->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_6->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_6->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_6->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_6->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_6->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_6->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_6->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_8_To_10");
    ui->spinBox_V_open_12_10_6->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_6->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_6->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_6->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_6->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_6->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_6->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_6->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_8_To_10");
    ui->spinBox_V_end_12_10_6->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_6->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_6->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_6->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_6->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_6->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_6->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_6->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_8_To_10");
    ui->spinBox_V_start_close_12_10_6->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_6->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_6->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_6->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_6->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_6->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_6->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_6->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_8_To_10");
    ui->spinBox_V_close_10_12_6->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_6->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_6->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_6->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_6->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_6->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_6->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_6->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_8_To_10");
    ui->spinBox_V_End_Close_10_12_6->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_6->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_6->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_6->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_6->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_6->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_6->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_6->setValue( setting.value("-10").toInt());
    setting.endGroup();


    setting.beginGroup("V_Start_Open_10_To_12");
    ui->spinBox_V_start_12_10_7->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_8_10_7->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_4_8_7->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_0_4_7->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_N4_0_7->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_N8_N4_7->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_N10_N8_7->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_N12_N10_7->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Opening_10_To_12");
    ui->spinBox_V_open_12_10_7->setValue( setting.value("12").toInt());
    ui->spinBox_V_open_8_10_7->setValue( setting.value("10").toInt());
    ui->spinBox_V_open_4_8_7->setValue( setting.value("8").toInt());
    ui->spinBox_V_open_0_4_7->setValue( setting.value("4").toInt());
    ui->spinBox_V_open_N4_0_7->setValue( setting.value("0").toInt());
    ui->spinBox_V_open_N8_N4_7->setValue( setting.value("-4").toInt());
    ui->spinBox_V_open_N10_N8_7->setValue( setting.value("-8").toInt());
    ui->spinBox_V_open_N12_N10_7->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Open_10_To_12");
    ui->spinBox_V_end_12_10_7->setValue( setting.value("12").toInt());
    ui->spinBox_V_end_8_10_7->setValue( setting.value("10").toInt());
    ui->spinBox_V_end_4_8_7->setValue( setting.value("8").toInt());
    ui->spinBox_V_end_0_4_7->setValue( setting.value("4").toInt());
    ui->spinBox_V_end_N4_0_7->setValue( setting.value("0").toInt());
    ui->spinBox_V_end_N8_N4_7->setValue( setting.value("-4").toInt());
    ui->spinBox_V_end_N10_N8_7->setValue( setting.value("-8").toInt());
    ui->spinBox_V_end_N12_N10_7->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Start_Close_10_To_12");
    ui->spinBox_V_start_close_12_10_7->setValue( setting.value("12").toInt());
    ui->spinBox_V_start_close_8_10_7->setValue( setting.value("10").toInt());
    ui->spinBox_V_start_close_4_8_7->setValue( setting.value("8").toInt());
    ui->spinBox_V_start_close_0_4_7->setValue( setting.value("4").toInt());
    ui->spinBox_V_start_close_N4_0_7->setValue( setting.value("0").toInt());
    ui->spinBox_V_start_close_N8_N4_7->setValue( setting.value("-4").toInt());
    ui->spinBox_V_start_close_N10_N8_7->setValue( setting.value("-8").toInt());
    ui->spinBox_V_start_close_N12_N10_7->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_Closeing_10_To_12");
    ui->spinBox_V_close_10_12_7->setValue( setting.value("12").toInt());
    ui->spinBox_V_close_8_10_7->setValue( setting.value("10").toInt());
    ui->spinBox_V_close_4_8_7->setValue( setting.value("8").toInt());
    ui->spinBox_V_close_0_4_7->setValue( setting.value("4").toInt());
    ui->spinBox_V_close_N4_0_7->setValue( setting.value("0").toInt());
    ui->spinBox_V_close_N8_N4_7->setValue( setting.value("-4").toInt());
    ui->spinBox_V_close_N10_N8_7->setValue( setting.value("-8").toInt());
    ui->spinBox_V_close_N12_N10_7->setValue( setting.value("-10").toInt());
    setting.endGroup();
    setting.beginGroup("V_end_Close_10_To_12");
    ui->spinBox_V_End_Close_10_12_7->setValue( setting.value("12").toInt());
    ui->spinBox_V_End_close_8_10_7->setValue( setting.value("10").toInt());
    ui->spinBox_V_End_close_4_8_7->setValue( setting.value("8").toInt());
    ui->spinBox_V_End_close_0_4_7->setValue( setting.value("4").toInt());
    ui->spinBox_V_End_close_N4_0_7->setValue( setting.value("0").toInt());
    ui->spinBox_V_End_close_N8_N4_7->setValue( setting.value("-4").toInt());
    ui->spinBox_V_End_close_N10_N8_7->setValue( setting.value("-8").toInt());
    ui->spinBox_V_End_close_N12_N10_7->setValue( setting.value("-10").toInt());
    setting.endGroup();

}


void MainWindow::writeINISetting(int16_t pagenumb )
{
    QSettings setting("IGLS2LCD.ini","setting");
    switch (pagenumb)
    {
    case 1:
        setting.beginGroup("V_Start_Open_N12_To_N10");
        setting.setValue("12",ui->spinBox_V_start_12_10->value());
        setting.setValue("10",ui->spinBox_V_start_8_10->value());
        setting.setValue("8",ui->spinBox_V_start_4_8->value());
        setting.setValue("4",ui->spinBox_V_start_0_4->value());
        setting.setValue("0",ui->spinBox_V_start_N4_0->value());
        setting.setValue("-4",ui->spinBox_V_start_N8_N4->value());
        setting.setValue("-8",ui->spinBox_V_start_N10_N8->value());
        setting.setValue("-10",ui->spinBox_V_start_N12_N10->value());
        setting.endGroup();
        setting.beginGroup("V_Opening_N12_To_N10");
        setting.setValue("12",ui->spinBox_V_open_12_10->value());
        setting.setValue("10",ui->spinBox_V_open_8_10->value());
        setting.setValue("8",ui->spinBox_V_open_4_8->value());
        setting.setValue("4",ui->spinBox_V_open_0_4->value());
        setting.setValue("0",ui->spinBox_V_open_N4_0->value());
        setting.setValue("-4",ui->spinBox_V_open_N8_N4->value());
        setting.setValue("-8",ui->spinBox_V_open_N10_N8->value());
        setting.setValue("-10",ui->spinBox_V_open_N12_N10->value());
        setting.endGroup();
        setting.beginGroup("V_end_Open_N12_To_N10");
        setting.setValue("12",ui->spinBox_V_end_12_10->value());
        setting.setValue("10",ui->spinBox_V_end_8_10->value());
        setting.setValue("8",ui->spinBox_V_end_4_8->value());
        setting.setValue("4",ui->spinBox_V_end_0_4->value());
        setting.setValue("0",ui->spinBox_V_end_N4_0->value());
        setting.setValue("-4",ui->spinBox_V_end_N8_N4->value());
        setting.setValue("-8",ui->spinBox_V_end_N10_N8->value());
        setting.setValue("-10",ui->spinBox_V_end_N12_N10->value());
        setting.endGroup();
        setting.beginGroup("V_Start_Close_N12_To_N10");
        setting.setValue("12",ui->spinBox_V_start_close_12_10->value());
        setting.setValue("10",ui->spinBox_V_start_close_8_10->value());
        setting.setValue("8",ui->spinBox_V_start_close_4_8->value());
        setting.setValue("4",ui->spinBox_V_start_close_0_4->value());
        setting.setValue("0",ui->spinBox_V_start_close_N4_0->value());
        setting.setValue("-4",ui->spinBox_V_start_close_N8_N4->value());
        setting.setValue("-8",ui->spinBox_V_start_close_N10_N8->value());
        setting.setValue("-10",ui->spinBox_V_start_close_N12_N10->value());
        setting.endGroup();
        setting.beginGroup("V_Closeing_N12_To_N10");
        setting.setValue("12",ui->spinBox_V_close_10_12->value());
        setting.setValue("10",ui->spinBox_V_close_8_10->value());
        setting.setValue("8",ui->spinBox_V_close_4_8->value());
        setting.setValue("4",ui->spinBox_V_close_0_4->value());
        setting.setValue("0",ui->spinBox_V_close_N4_0->value());
        setting.setValue("-4",ui->spinBox_V_close_N8_N4->value());
        setting.setValue("-8",ui->spinBox_V_close_N10_N8->value());
        setting.setValue("-10",ui->spinBox_V_close_N12_N10->value());
        setting.endGroup();
        setting.beginGroup("V_end_Close_N12_To_N10");
        setting.setValue("12",ui->spinBox_V_End_Close_10_12->value());
        setting.setValue("10",ui->spinBox_V_End_close_8_10->value());
        setting.setValue("8",ui->spinBox_V_End_close_4_8->value());
        setting.setValue("4",ui->spinBox_V_End_close_0_4->value());
        setting.setValue("0",ui->spinBox_V_End_close_N4_0->value());
        setting.setValue("-4",ui->spinBox_V_End_close_N8_N4->value());
        setting.setValue("-8",ui->spinBox_V_End_close_N10_N8->value());
        setting.setValue("-10",ui->spinBox_V_End_close_N12_N10->value());
        setting.endGroup();
        break;
    case 2:
        setting.beginGroup("V_Start_Open_N10_To_N8");
        setting.setValue("12",ui->spinBox_V_start_12_10_1->value());
        setting.setValue("10",ui->spinBox_V_start_8_10_1->value());
        setting.setValue("8",ui->spinBox_V_start_4_8_1->value());
        setting.setValue("4",ui->spinBox_V_start_0_4_1->value());
        setting.setValue("0",ui->spinBox_V_start_N4_0_1->value());
        setting.setValue("-4",ui->spinBox_V_start_N8_N4_1->value());
        setting.setValue("-8",ui->spinBox_V_start_N10_N8_1->value());
        setting.setValue("-10",ui->spinBox_V_start_N12_N10_1->value());
        setting.endGroup();
        setting.beginGroup("V_Opening_N10_To_N8");
        setting.setValue("12",ui->spinBox_V_open_12_10_1->value());
        setting.setValue("10",ui->spinBox_V_open_8_10_1->value());
        setting.setValue("8",ui->spinBox_V_open_4_8_1->value());
        setting.setValue("4",ui->spinBox_V_open_0_4_1->value());
        setting.setValue("0",ui->spinBox_V_open_N4_0_1->value());
        setting.setValue("-4",ui->spinBox_V_open_N8_N4_1->value());
        setting.setValue("-8",ui->spinBox_V_open_N10_N8_1->value());
        setting.setValue("-10",ui->spinBox_V_open_N12_N10_1->value());
        setting.endGroup();
        setting.beginGroup("V_end_Open_N10_To_N8");
        setting.setValue("12",ui->spinBox_V_end_12_10_1->value());
        setting.setValue("10",ui->spinBox_V_end_8_10_1->value());
        setting.setValue("8",ui->spinBox_V_end_4_8_1->value());
        setting.setValue("4",ui->spinBox_V_end_0_4_1->value());
        setting.setValue("0",ui->spinBox_V_end_N4_0_1->value());
        setting.setValue("-4",ui->spinBox_V_end_N8_N4_1->value());
        setting.setValue("-8",ui->spinBox_V_end_N10_N8_1->value());
        setting.setValue("-10",ui->spinBox_V_end_N12_N10_1->value());
        setting.endGroup();
        setting.beginGroup("V_Start_Close_N10_To_N8");
        setting.setValue("12",ui->spinBox_V_start_close_12_10_1->value());
        setting.setValue("10",ui->spinBox_V_start_close_8_10_1->value());
        setting.setValue("8",ui->spinBox_V_start_close_4_8_1->value());
        setting.setValue("4",ui->spinBox_V_start_close_0_4_1->value());
        setting.setValue("0",ui->spinBox_V_start_close_N4_0_1->value());
        setting.setValue("-4",ui->spinBox_V_start_close_N8_N4_1->value());
        setting.setValue("-8",ui->spinBox_V_start_close_N10_N8_1->value());
        setting.setValue("-10",ui->spinBox_V_start_close_N12_N10_1->value());
        setting.endGroup();
        setting.beginGroup("V_Closeing_N10_To_N8");
        setting.setValue("12",ui->spinBox_V_close_10_12_1->value());
        setting.setValue("10",ui->spinBox_V_close_8_10_1->value());
        setting.setValue("8",ui->spinBox_V_close_4_8_1->value());
        setting.setValue("4",ui->spinBox_V_close_0_4_1->value());
        setting.setValue("0",ui->spinBox_V_close_N4_0_1->value());
        setting.setValue("-4",ui->spinBox_V_close_N8_N4_1->value());
        setting.setValue("-8",ui->spinBox_V_close_N10_N8_1->value());
        setting.setValue("-10",ui->spinBox_V_close_N12_N10_1->value());
        setting.endGroup();
        setting.beginGroup("V_end_Close_N10_To_N8");
        setting.setValue("12",ui->spinBox_V_End_Close_10_12_1->value());
        setting.setValue("10",ui->spinBox_V_End_close_8_10_1->value());
        setting.setValue("8",ui->spinBox_V_End_close_4_8_1->value());
        setting.setValue("4",ui->spinBox_V_End_close_0_4_1->value());
        setting.setValue("0",ui->spinBox_V_End_close_N4_0_1->value());
        setting.setValue("-4",ui->spinBox_V_End_close_N8_N4_1->value());
        setting.setValue("-8",ui->spinBox_V_End_close_N10_N8_1->value());
        setting.setValue("-10",ui->spinBox_V_End_close_N12_N10_1->value());
        setting.endGroup();
        break;
    case 3:
        setting.beginGroup("V_Start_Open_N8_To_N5");
        setting.setValue("12",ui->spinBox_V_start_12_10_2->value());
        setting.setValue("10",ui->spinBox_V_start_8_10_2->value());
        setting.setValue("8",ui->spinBox_V_start_4_8_2->value());
        setting.setValue("4",ui->spinBox_V_start_0_4_2->value());
        setting.setValue("0",ui->spinBox_V_start_N4_0_2->value());
        setting.setValue("-4",ui->spinBox_V_start_N8_N4_2->value());
        setting.setValue("-8",ui->spinBox_V_start_N10_N8_2->value());
        setting.setValue("-10",ui->spinBox_V_start_N12_N10_2->value());
        setting.endGroup();
        setting.beginGroup("V_Opening_N8_To_N5");
        setting.setValue("12",ui->spinBox_V_open_12_10_2->value());
        setting.setValue("10",ui->spinBox_V_open_8_10_2->value());
        setting.setValue("8",ui->spinBox_V_open_4_8_2->value());
        setting.setValue("4",ui->spinBox_V_open_0_4_2->value());
        setting.setValue("0",ui->spinBox_V_open_N4_0_2->value());
        setting.setValue("-4",ui->spinBox_V_open_N8_N4_2->value());
        setting.setValue("-8",ui->spinBox_V_open_N10_N8_2->value());
        setting.setValue("-10",ui->spinBox_V_open_N12_N10_2->value());
        setting.endGroup();
        setting.beginGroup("V_end_Open_N8_To_N5");
        setting.setValue("12",ui->spinBox_V_end_12_10_2->value());
        setting.setValue("10",ui->spinBox_V_end_8_10_2->value());
        setting.setValue("8",ui->spinBox_V_end_4_8_2->value());
        setting.setValue("4",ui->spinBox_V_end_0_4_2->value());
        setting.setValue("0",ui->spinBox_V_end_N4_0_2->value());
        setting.setValue("-4",ui->spinBox_V_end_N8_N4_2->value());
        setting.setValue("-8",ui->spinBox_V_end_N10_N8_2->value());
        setting.setValue("-10",ui->spinBox_V_end_N12_N10_2->value());
        setting.endGroup();
        setting.beginGroup("V_Start_Close_N8_To_N5");
        setting.setValue("12",ui->spinBox_V_start_close_12_10_2->value());
        setting.setValue("10",ui->spinBox_V_start_close_8_10_2->value());
        setting.setValue("8",ui->spinBox_V_start_close_4_8_2->value());
        setting.setValue("4",ui->spinBox_V_start_close_0_4_2->value());
        setting.setValue("0",ui->spinBox_V_start_close_N4_0_2->value());
        setting.setValue("-4",ui->spinBox_V_start_close_N8_N4_2->value());
        setting.setValue("-8",ui->spinBox_V_start_close_N10_N8_2->value());
        setting.setValue("-10",ui->spinBox_V_start_close_N12_N10_2->value());
        setting.endGroup();
        setting.beginGroup("V_Closeing_N8_To_N5");
        setting.setValue("12",ui->spinBox_V_close_10_12_2->value());
        setting.setValue("10",ui->spinBox_V_close_8_10_2->value());
        setting.setValue("8",ui->spinBox_V_close_4_8_2->value());
        setting.setValue("4",ui->spinBox_V_close_0_4_2->value());
        setting.setValue("0",ui->spinBox_V_close_N4_0_2->value());
        setting.setValue("-4",ui->spinBox_V_close_N8_N4_2->value());
        setting.setValue("-8",ui->spinBox_V_close_N10_N8_2->value());
        setting.setValue("-10",ui->spinBox_V_close_N12_N10_2->value());
        setting.endGroup();
        setting.beginGroup("V_end_Close_N8_To_N5");
        setting.setValue("12",ui->spinBox_V_End_Close_10_12_2->value());
        setting.setValue("10",ui->spinBox_V_End_close_8_10_2->value());
        setting.setValue("8",ui->spinBox_V_End_close_4_8_2->value());
        setting.setValue("4",ui->spinBox_V_End_close_0_4_2->value());
        setting.setValue("0",ui->spinBox_V_End_close_N4_0_2->value());
        setting.setValue("-4",ui->spinBox_V_End_close_N8_N4_2->value());
        setting.setValue("-8",ui->spinBox_V_End_close_N10_N8_2->value());
        setting.setValue("-10",ui->spinBox_V_End_close_N12_N10_2->value());
        setting.endGroup();
        break;
    case 4:
        setting.beginGroup("V_Start_Open_N5_To_0");
        setting.setValue("12",ui->spinBox_V_start_12_10_3->value());
        setting.setValue("10",ui->spinBox_V_start_8_10_3->value());
        setting.setValue("8",ui->spinBox_V_start_4_8_3->value());
        setting.setValue("4",ui->spinBox_V_start_0_4_3->value());
        setting.setValue("0",ui->spinBox_V_start_N4_0_3->value());
        setting.setValue("-4",ui->spinBox_V_start_N8_N4_3->value());
        setting.setValue("-8",ui->spinBox_V_start_N10_N8_3->value());
        setting.setValue("-10",ui->spinBox_V_start_N12_N10_3->value());
        setting.endGroup();
        setting.beginGroup("V_Opening_N5_To_0");
        setting.setValue("12",ui->spinBox_V_open_12_10_3->value());
        setting.setValue("10",ui->spinBox_V_open_8_10_3->value());
        setting.setValue("8",ui->spinBox_V_open_4_8_3->value());
        setting.setValue("4",ui->spinBox_V_open_0_4_3->value());
        setting.setValue("0",ui->spinBox_V_open_N4_0_3->value());
        setting.setValue("-4",ui->spinBox_V_open_N8_N4_3->value());
        setting.setValue("-8",ui->spinBox_V_open_N10_N8_3->value());
        setting.setValue("-10",ui->spinBox_V_open_N12_N10_3->value());
        setting.endGroup();
        setting.beginGroup("V_end_Open_N5_To_0");
        setting.setValue("12",ui->spinBox_V_end_12_10_3->value());
        setting.setValue("10",ui->spinBox_V_end_8_10_3->value());
        setting.setValue("8",ui->spinBox_V_end_4_8_3->value());
        setting.setValue("4",ui->spinBox_V_end_0_4_3->value());
        setting.setValue("0",ui->spinBox_V_end_N4_0_3->value());
        setting.setValue("-4",ui->spinBox_V_end_N8_N4_3->value());
        setting.setValue("-8",ui->spinBox_V_end_N10_N8_3->value());
        setting.setValue("-10",ui->spinBox_V_end_N12_N10_3->value());
        setting.endGroup();
        setting.beginGroup("V_Start_Close_N5_To_0");
        setting.setValue("12",ui->spinBox_V_start_close_12_10_3->value());
        setting.setValue("10",ui->spinBox_V_start_close_8_10_3->value());
        setting.setValue("8",ui->spinBox_V_start_close_4_8_3->value());
        setting.setValue("4",ui->spinBox_V_start_close_0_4_3->value());
        setting.setValue("0",ui->spinBox_V_start_close_N4_0_3->value());
        setting.setValue("-4",ui->spinBox_V_start_close_N8_N4_3->value());
        setting.setValue("-8",ui->spinBox_V_start_close_N10_N8_3->value());
        setting.setValue("-10",ui->spinBox_V_start_close_N12_N10_3->value());
        setting.endGroup();
        setting.beginGroup("V_Closeing_N5_To_0");
        setting.setValue("12",ui->spinBox_V_close_10_12_3->value());
        setting.setValue("10",ui->spinBox_V_close_8_10_3->value());
        setting.setValue("8",ui->spinBox_V_close_4_8_3->value());
        setting.setValue("4",ui->spinBox_V_close_0_4_3->value());
        setting.setValue("0",ui->spinBox_V_close_N4_0_3->value());
        setting.setValue("-4",ui->spinBox_V_close_N8_N4_3->value());
        setting.setValue("-8",ui->spinBox_V_close_N10_N8_3->value());
        setting.setValue("-10",ui->spinBox_V_close_N12_N10_3->value());
        setting.endGroup();
        setting.beginGroup("V_end_Close_N5_To_0");
        setting.setValue("12",ui->spinBox_V_End_Close_10_12_3->value());
        setting.setValue("10",ui->spinBox_V_End_close_8_10_3->value());
        setting.setValue("8",ui->spinBox_V_End_close_4_8_3->value());
        setting.setValue("4",ui->spinBox_V_End_close_0_4_3->value());
        setting.setValue("0",ui->spinBox_V_End_close_N4_0_3->value());
        setting.setValue("-4",ui->spinBox_V_End_close_N8_N4_3->value());
        setting.setValue("-8",ui->spinBox_V_End_close_N10_N8_3->value());
        setting.setValue("-10",ui->spinBox_V_End_close_N12_N10_3->value());
        setting.endGroup();
        break;
    case 5:
        setting.beginGroup("V_Start_Open_0_To_5");
        setting.setValue("12",ui->spinBox_V_start_12_10_4->value());
        setting.setValue("10",ui->spinBox_V_start_8_10_4->value());
        setting.setValue("8",ui->spinBox_V_start_4_8_4->value());
        setting.setValue("4",ui->spinBox_V_start_0_4_4->value());
        setting.setValue("0",ui->spinBox_V_start_N4_0_4->value());
        setting.setValue("-4",ui->spinBox_V_start_N8_N4_4->value());
        setting.setValue("-8",ui->spinBox_V_start_N10_N8_4->value());
        setting.setValue("-10",ui->spinBox_V_start_N12_N10_4->value());
        setting.endGroup();
        setting.beginGroup("V_Opening_0_To_5");
        setting.setValue("12",ui->spinBox_V_open_12_10_4->value());
        setting.setValue("10",ui->spinBox_V_open_8_10_4->value());
        setting.setValue("8",ui->spinBox_V_open_4_8_4->value());
        setting.setValue("4",ui->spinBox_V_open_0_4_4->value());
        setting.setValue("0",ui->spinBox_V_open_N4_0_4->value());
        setting.setValue("-4",ui->spinBox_V_open_N8_N4_4->value());
        setting.setValue("-8",ui->spinBox_V_open_N10_N8_4->value());
        setting.setValue("-10",ui->spinBox_V_open_N12_N10_4->value());
        setting.endGroup();
        setting.beginGroup("V_end_Open_0_To_5");
        setting.setValue("12",ui->spinBox_V_end_12_10_4->value());
        setting.setValue("10",ui->spinBox_V_end_8_10_4->value());
        setting.setValue("8",ui->spinBox_V_end_4_8_4->value());
        setting.setValue("4",ui->spinBox_V_end_0_4_4->value());
        setting.setValue("0",ui->spinBox_V_end_N4_0_4->value());
        setting.setValue("-4",ui->spinBox_V_end_N8_N4_4->value());
        setting.setValue("-8",ui->spinBox_V_end_N10_N8_4->value());
        setting.setValue("-10",ui->spinBox_V_end_N12_N10_4->value());
        setting.endGroup();
        setting.beginGroup("V_Start_Close_0_To_5");
        setting.setValue("12",ui->spinBox_V_start_close_12_10_4->value());
        setting.setValue("10",ui->spinBox_V_start_close_8_10_4->value());
        setting.setValue("8",ui->spinBox_V_start_close_4_8_4->value());
        setting.setValue("4",ui->spinBox_V_start_close_0_4_4->value());
        setting.setValue("0",ui->spinBox_V_start_close_N4_0_4->value());
        setting.setValue("-4",ui->spinBox_V_start_close_N8_N4_4->value());
        setting.setValue("-8",ui->spinBox_V_start_close_N10_N8_4->value());
        setting.setValue("-10",ui->spinBox_V_start_close_N12_N10_4->value());
        setting.endGroup();
        setting.beginGroup("V_Closeing_0_To_5");
        setting.setValue("12",ui->spinBox_V_close_10_12_4->value());
        setting.setValue("10",ui->spinBox_V_close_8_10_4->value());
        setting.setValue("8",ui->spinBox_V_close_4_8_4->value());
        setting.setValue("4",ui->spinBox_V_close_0_4_4->value());
        setting.setValue("0",ui->spinBox_V_close_N4_0_4->value());
        setting.setValue("-4",ui->spinBox_V_close_N8_N4_4->value());
        setting.setValue("-8",ui->spinBox_V_close_N10_N8_4->value());
        setting.setValue("-10",ui->spinBox_V_close_N12_N10_4->value());
        setting.endGroup();
        setting.beginGroup("V_end_Close_0_To_5");
        setting.setValue("12",ui->spinBox_V_End_Close_10_12_4->value());
        setting.setValue("10",ui->spinBox_V_End_close_8_10_4->value());
        setting.setValue("8",ui->spinBox_V_End_close_4_8_4->value());
        setting.setValue("4",ui->spinBox_V_End_close_0_4_4->value());
        setting.setValue("0",ui->spinBox_V_End_close_N4_0_4->value());
        setting.setValue("-4",ui->spinBox_V_End_close_N8_N4_4->value());
        setting.setValue("-8",ui->spinBox_V_End_close_N10_N8_4->value());
        setting.setValue("-10",ui->spinBox_V_End_close_N12_N10_4->value());
        setting.endGroup();
        break;

    case 6:
        setting.beginGroup("V_Start_Open_5_To_8");
        setting.setValue("12",ui->spinBox_V_start_12_10_5->value());
        setting.setValue("10",ui->spinBox_V_start_8_10_5->value());
        setting.setValue("8",ui->spinBox_V_start_4_8_5->value());
        setting.setValue("4",ui->spinBox_V_start_0_4_5->value());
        setting.setValue("0",ui->spinBox_V_start_N4_0_5->value());
        setting.setValue("-4",ui->spinBox_V_start_N8_N4_5->value());
        setting.setValue("-8",ui->spinBox_V_start_N10_N8_5->value());
        setting.setValue("-10",ui->spinBox_V_start_N12_N10_5->value());
        setting.endGroup();
        setting.beginGroup("V_Opening_0_To_5");
        setting.setValue("12",ui->spinBox_V_open_12_10_5->value());
        setting.setValue("10",ui->spinBox_V_open_8_10_5->value());
        setting.setValue("8",ui->spinBox_V_open_4_8_5->value());
        setting.setValue("4",ui->spinBox_V_open_0_4_5->value());
        setting.setValue("0",ui->spinBox_V_open_N4_0_5->value());
        setting.setValue("-4",ui->spinBox_V_open_N8_N4_5->value());
        setting.setValue("-8",ui->spinBox_V_open_N10_N8_5->value());
        setting.setValue("-10",ui->spinBox_V_open_N12_N10_5->value());
        setting.endGroup();
        setting.beginGroup("V_end_Open_0_To_5");
        setting.setValue("12",ui->spinBox_V_end_12_10_5->value());
        setting.setValue("10",ui->spinBox_V_end_8_10_5->value());
        setting.setValue("8",ui->spinBox_V_end_4_8_5->value());
        setting.setValue("4",ui->spinBox_V_end_0_4_5->value());
        setting.setValue("0",ui->spinBox_V_end_N4_0_5->value());
        setting.setValue("-4",ui->spinBox_V_end_N8_N4_5->value());
        setting.setValue("-8",ui->spinBox_V_end_N10_N8_5->value());
        setting.setValue("-10",ui->spinBox_V_end_N12_N10_5->value());
        setting.endGroup();
        setting.beginGroup("V_Start_Close_0_To_5");
        setting.setValue("12",ui->spinBox_V_start_close_12_10_5->value());
        setting.setValue("10",ui->spinBox_V_start_close_8_10_5->value());
        setting.setValue("8",ui->spinBox_V_start_close_4_8_5->value());
        setting.setValue("4",ui->spinBox_V_start_close_0_4_5->value());
        setting.setValue("0",ui->spinBox_V_start_close_N4_0_5->value());
        setting.setValue("-4",ui->spinBox_V_start_close_N8_N4_5->value());
        setting.setValue("-8",ui->spinBox_V_start_close_N10_N8_5->value());
        setting.setValue("-10",ui->spinBox_V_start_close_N12_N10_5->value());
        setting.endGroup();
        setting.beginGroup("V_Closeing_0_To_5");
        setting.setValue("12",ui->spinBox_V_close_10_12_5->value());
        setting.setValue("10",ui->spinBox_V_close_8_10_5->value());
        setting.setValue("8",ui->spinBox_V_close_4_8_5->value());
        setting.setValue("4",ui->spinBox_V_close_0_4_5->value());
        setting.setValue("0",ui->spinBox_V_close_N4_0_5->value());
        setting.setValue("-4",ui->spinBox_V_close_N8_N4_5->value());
        setting.setValue("-8",ui->spinBox_V_close_N10_N8_5->value());
        setting.setValue("-10",ui->spinBox_V_close_N12_N10_5->value());
        setting.endGroup();
        setting.beginGroup("V_end_Close_0_To_5");
        setting.setValue("12",ui->spinBox_V_End_Close_10_12_5->value());
        setting.setValue("10",ui->spinBox_V_End_close_8_10_5->value());
        setting.setValue("8",ui->spinBox_V_End_close_4_8_5->value());
        setting.setValue("4",ui->spinBox_V_End_close_0_4_5->value());
        setting.setValue("0",ui->spinBox_V_End_close_N4_0_5->value());
        setting.setValue("-4",ui->spinBox_V_End_close_N8_N4_5->value());
        setting.setValue("-8",ui->spinBox_V_End_close_N10_N8_5->value());
        setting.setValue("-10",ui->spinBox_V_End_close_N12_N10_5->value());
        setting.endGroup();
        break;
    }
}

void MainWindow::UpdateSetting_Page1()
{
    qDebug()<<"UpdateSetting_Page1";
    ui->spinBox_V_start_12_10->  setValue( cProcessData.V_Open_Start_N12_To_N10.V_1 );
    ui->spinBox_V_start_8_10->   setValue( cProcessData.V_Open_Start_N12_To_N10.V_2 );
    ui->spinBox_V_start_4_8->    setValue( cProcessData.V_Open_Start_N12_To_N10.V_3 );
    ui->spinBox_V_start_0_4->    setValue( cProcessData.V_Open_Start_N12_To_N10.V_4 );
    ui->spinBox_V_start_N4_0->   setValue( cProcessData.V_Open_Start_N12_To_N10.V_5 );
    ui->spinBox_V_start_N8_N4->  setValue( cProcessData.V_Open_Start_N12_To_N10.V_6 );
    ui->spinBox_V_start_N10_N8-> setValue( cProcessData.V_Open_Start_N12_To_N10.V_7 );
    ui->spinBox_V_start_N12_N10->setValue( cProcessData.V_Open_Start_N12_To_N10.V_8 );
    
    ui->spinBox_V_open_12_10->  setValue( cProcessData.V_Opening_N12_To_N10.V_1 );
    ui->spinBox_V_open_8_10->   setValue( cProcessData.V_Opening_N12_To_N10.V_2 );
    ui->spinBox_V_open_4_8->    setValue( cProcessData.V_Opening_N12_To_N10.V_3 );
    ui->spinBox_V_open_0_4->    setValue( cProcessData.V_Opening_N12_To_N10.V_4 );
    ui->spinBox_V_open_N4_0->   setValue( cProcessData.V_Opening_N12_To_N10.V_5 );
    ui->spinBox_V_open_N8_N4->  setValue( cProcessData.V_Opening_N12_To_N10.V_6 );
    ui->spinBox_V_open_N10_N8-> setValue( cProcessData.V_Opening_N12_To_N10.V_7 );
    ui->spinBox_V_open_N12_N10->setValue( cProcessData.V_Opening_N12_To_N10.V_8 );

    ui->spinBox_V_end_12_10->  setValue( cProcessData.V_Open_End_N12_To_N10.V_1 );
    ui->spinBox_V_end_8_10->   setValue( cProcessData.V_Open_End_N12_To_N10.V_2 );
    ui->spinBox_V_end_4_8->    setValue( cProcessData.V_Open_End_N12_To_N10.V_3 );
    ui->spinBox_V_end_0_4->    setValue( cProcessData.V_Open_End_N12_To_N10.V_4 );
    ui->spinBox_V_end_N4_0->   setValue( cProcessData.V_Open_End_N12_To_N10.V_5 );
    ui->spinBox_V_end_N8_N4->  setValue( cProcessData.V_Open_End_N12_To_N10.V_6 );
    ui->spinBox_V_end_N10_N8-> setValue( cProcessData.V_Open_End_N12_To_N10.V_7 );
    ui->spinBox_V_end_N12_N10->setValue( cProcessData.V_Open_End_N12_To_N10.V_8 );

    ui->spinBox_V_start_close_12_10->setValue( cProcessData.V_Close_Start_N12_To_N10.V_1);
    ui->spinBox_V_start_close_8_10->setValue(cProcessData.V_Close_Start_N12_To_N10.V_2);
    ui->spinBox_V_start_close_4_8->setValue( cProcessData.V_Close_Start_N12_To_N10.V_3);
    ui->spinBox_V_start_close_0_4->setValue( cProcessData.V_Close_Start_N12_To_N10.V_4);
    ui->spinBox_V_start_close_N4_0->setValue( cProcessData.V_Close_Start_N12_To_N10.V_5);
    ui->spinBox_V_start_close_N8_N4->setValue( cProcessData.V_Close_Start_N12_To_N10.V_6);
    ui->spinBox_V_start_close_N10_N8->setValue( cProcessData.V_Close_Start_N12_To_N10.V_7);
    ui->spinBox_V_start_close_N12_N10->setValue( cProcessData.V_Close_Start_N12_To_N10.V_8);

    ui->spinBox_V_close_10_12->setValue( cProcessData.V_Closing_N12_To_N10.V_1);
    ui->spinBox_V_close_8_10->setValue( cProcessData.V_Closing_N12_To_N10.V_2);
    ui->spinBox_V_close_4_8->setValue( cProcessData.V_Closing_N12_To_N10.V_3);
    ui->spinBox_V_close_0_4->setValue(cProcessData. V_Closing_N12_To_N10.V_4);
    ui->spinBox_V_close_N4_0->setValue(cProcessData. V_Closing_N12_To_N10.V_5);
    ui->spinBox_V_close_N8_N4->setValue( cProcessData.V_Closing_N12_To_N10.V_6);
    ui->spinBox_V_close_N10_N8->setValue( cProcessData.V_Closing_N12_To_N10.V_7);
    ui->spinBox_V_close_N12_N10->setValue( cProcessData.V_Closing_N12_To_N10.V_8);

    ui->spinBox_V_End_Close_10_12->setValue( cProcessData.V_Close_End_N12_To_N10.V_1);
    ui->spinBox_V_End_close_8_10->setValue( cProcessData.V_Close_End_N12_To_N10.V_2);
    ui->spinBox_V_End_close_4_8->setValue( cProcessData.V_Close_End_N12_To_N10.V_3);
    ui->spinBox_V_End_close_0_4->setValue( cProcessData.V_Close_End_N12_To_N10.V_4);
    ui->spinBox_V_End_close_N4_0->setValue(cProcessData. V_Close_End_N12_To_N10.V_5);
    ui->spinBox_V_End_close_N8_N4->setValue( cProcessData.V_Close_End_N12_To_N10.V_6);
    ui->spinBox_V_End_close_N10_N8->setValue( cProcessData.V_Close_End_N12_To_N10.V_7);
    ui->spinBox_V_End_close_N12_N10->setValue( cProcessData.V_Close_End_N12_To_N10.V_8);
}


void MainWindow::UpdateSetting_Page2()
{
    qDebug()<<"UpdateSetting_Page2";
    ui->spinBox_V_start_12_10_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_1 );
    ui->spinBox_V_start_8_10_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_2 );
    ui->spinBox_V_start_4_8_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_3 );
    ui->spinBox_V_start_0_4_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_4 );
    ui->spinBox_V_start_N4_0_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_5 );
    ui->spinBox_V_start_N8_N4_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_6 );
    ui->spinBox_V_start_N10_N8_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_7 );
    ui->spinBox_V_start_N12_N10_1->setValue( cProcessData.V_Open_Start_N10_To_N8.V_8 );

    ui->spinBox_V_open_12_10_1->setValue( cProcessData.V_Opening_N10_To_N8.V_1 );
    ui->spinBox_V_open_8_10_1->setValue( cProcessData.V_Opening_N10_To_N8.V_2 );
    ui->spinBox_V_open_4_8_1->setValue( cProcessData.V_Opening_N10_To_N8.V_3 );
    ui->spinBox_V_open_0_4_1->setValue( cProcessData.V_Opening_N10_To_N8.V_4 );
    ui->spinBox_V_open_N4_0_1->setValue( cProcessData.V_Opening_N10_To_N8.V_5 );
    ui->spinBox_V_open_N8_N4_1->setValue( cProcessData.V_Opening_N10_To_N8.V_6 );
    ui->spinBox_V_open_N10_N8_1->setValue( cProcessData.V_Opening_N10_To_N8.V_7 );
    ui->spinBox_V_open_N12_N10_1->setValue( cProcessData.V_Opening_N10_To_N8.V_8 );

    ui->spinBox_V_end_12_10_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_1 );
    ui->spinBox_V_end_8_10_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_2 );
    ui->spinBox_V_end_4_8_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_3 );
    ui->spinBox_V_end_0_4_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_4 );
    ui->spinBox_V_end_N4_0_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_5 );
    ui->spinBox_V_end_N8_N4_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_6 );
    ui->spinBox_V_end_N10_N8_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_7 );
    ui->spinBox_V_end_N12_N10_1->setValue( cProcessData.V_Open_End_N10_To_N8.V_8 );

    ui->spinBox_V_start_close_12_10_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_1);
    ui->spinBox_V_start_close_8_10_1->setValue(cProcessData.V_Close_Start_N10_To_N8.V_2);
    ui->spinBox_V_start_close_4_8_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_3);
    ui->spinBox_V_start_close_0_4_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_4);
    ui->spinBox_V_start_close_N4_0_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_5);
    ui->spinBox_V_start_close_N8_N4_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_6);
    ui->spinBox_V_start_close_N10_N8_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_7);
    ui->spinBox_V_start_close_N12_N10_1->setValue( cProcessData.V_Close_Start_N10_To_N8.V_8);

    ui->spinBox_V_close_10_12_1->setValue( cProcessData.V_Closing_N10_To_N8.V_1);
    ui->spinBox_V_close_8_10_1->setValue( cProcessData.V_Closing_N10_To_N8.V_2);
    ui->spinBox_V_close_4_8_1->setValue( cProcessData.V_Closing_N10_To_N8.V_3);
    ui->spinBox_V_close_0_4_1->setValue(cProcessData. V_Closing_N10_To_N8.V_4);
    ui->spinBox_V_close_N4_0_1->setValue(cProcessData. V_Closing_N10_To_N8.V_5);
    ui->spinBox_V_close_N8_N4_1->setValue( cProcessData.V_Closing_N10_To_N8.V_6);
    ui->spinBox_V_close_N10_N8_1->setValue( cProcessData.V_Closing_N10_To_N8.V_7);
    ui->spinBox_V_close_N12_N10_1->setValue( cProcessData.V_Closing_N10_To_N8.V_8);

    ui->spinBox_V_End_Close_10_12_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_1);
    ui->spinBox_V_End_close_8_10_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_2);
    ui->spinBox_V_End_close_4_8_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_3);
    ui->spinBox_V_End_close_0_4_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_4);
    ui->spinBox_V_End_close_N4_0_1->setValue(cProcessData. V_Close_End_N10_To_N8.V_5);
    ui->spinBox_V_End_close_N8_N4_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_6);
    ui->spinBox_V_End_close_N10_N8_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_7);
    ui->spinBox_V_End_close_N12_N10_1->setValue( cProcessData.V_Close_End_N10_To_N8.V_8);
}


void MainWindow::UpdateSetting_Page3()
{
    qDebug()<<"UpdateSetting_Page3";
    ui->spinBox_V_start_12_10_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_1 );
    ui->spinBox_V_start_8_10_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_2 );
    ui->spinBox_V_start_4_8_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_3 );
    ui->spinBox_V_start_0_4_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_4 );
    ui->spinBox_V_start_N4_0_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_5 );
    ui->spinBox_V_start_N8_N4_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_6 );
    ui->spinBox_V_start_N10_N8_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_7 );
    ui->spinBox_V_start_N12_N10_2->setValue( cProcessData.V_Open_Start_N8_To_N5.V_8 );

    ui->spinBox_V_open_12_10_2->setValue( cProcessData.V_Opening_N8_To_N5.V_1 );
    ui->spinBox_V_open_8_10_2->setValue( cProcessData.V_Opening_N8_To_N5.V_2 );
    ui->spinBox_V_open_4_8_2->setValue( cProcessData.V_Opening_N8_To_N5.V_3 );
    ui->spinBox_V_open_0_4_2->setValue( cProcessData.V_Opening_N8_To_N5.V_4 );
    ui->spinBox_V_open_N4_0_2->setValue( cProcessData.V_Opening_N8_To_N5.V_5 );
    ui->spinBox_V_open_N8_N4_2->setValue( cProcessData.V_Opening_N8_To_N5.V_6 );
    ui->spinBox_V_open_N10_N8_2->setValue( cProcessData.V_Opening_N8_To_N5.V_7 );
    ui->spinBox_V_open_N12_N10_2->setValue( cProcessData.V_Opening_N8_To_N5.V_8 );

    ui->spinBox_V_end_12_10_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_1 );
    ui->spinBox_V_end_8_10_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_2 );
    ui->spinBox_V_end_4_8_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_3 );
    ui->spinBox_V_end_0_4_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_4 );
    ui->spinBox_V_end_N4_0_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_5 );
    ui->spinBox_V_end_N8_N4_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_6 );
    ui->spinBox_V_end_N10_N8_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_7 );
    ui->spinBox_V_end_N12_N10_2->setValue( cProcessData.V_Open_End_N8_To_N5.V_8 );

    ui->spinBox_V_start_close_12_10_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_1);
    ui->spinBox_V_start_close_8_10_2->setValue(cProcessData.V_Close_Start_N8_To_N5.V_2);
    ui->spinBox_V_start_close_4_8_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_3);
    ui->spinBox_V_start_close_0_4_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_4);
    ui->spinBox_V_start_close_N4_0_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_5);
    ui->spinBox_V_start_close_N8_N4_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_6);
    ui->spinBox_V_start_close_N10_N8_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_7);
    ui->spinBox_V_start_close_N12_N10_2->setValue( cProcessData.V_Close_Start_N8_To_N5.V_8);

    ui->spinBox_V_close_10_12_2->setValue( cProcessData.V_Closing_N8_To_N5.V_1);
    ui->spinBox_V_close_8_10_2->setValue( cProcessData.V_Closing_N8_To_N5.V_2);
    ui->spinBox_V_close_4_8_2->setValue( cProcessData.V_Closing_N8_To_N5.V_3);
    ui->spinBox_V_close_0_4_2->setValue(cProcessData. V_Closing_N8_To_N5.V_4);
    ui->spinBox_V_close_N4_0_2->setValue(cProcessData. V_Closing_N8_To_N5.V_5);
    ui->spinBox_V_close_N8_N4_2->setValue( cProcessData.V_Closing_N8_To_N5.V_6);
    ui->spinBox_V_close_N10_N8_2->setValue( cProcessData.V_Closing_N8_To_N5.V_7);
    ui->spinBox_V_close_N12_N10_2->setValue( cProcessData.V_Closing_N8_To_N5.V_8);

    ui->spinBox_V_End_Close_10_12_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_1);
    ui->spinBox_V_End_close_8_10_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_2);
    ui->spinBox_V_End_close_4_8_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_3);
    ui->spinBox_V_End_close_0_4_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_4);
    ui->spinBox_V_End_close_N4_0_2->setValue(cProcessData. V_Close_End_N8_To_N5.V_5);
    ui->spinBox_V_End_close_N8_N4_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_6);
    ui->spinBox_V_End_close_N10_N8_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_7);
    ui->spinBox_V_End_close_N12_N10_2->setValue( cProcessData.V_Close_End_N8_To_N5.V_8);
}



void MainWindow::UpdateSetting_Page4()
{
    qDebug()<<"UpdateSetting_Page4";
    ui->spinBox_V_start_12_10_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_1 );
    ui->spinBox_V_start_8_10_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_2 );
    ui->spinBox_V_start_4_8_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_3 );
    ui->spinBox_V_start_0_4_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_4 );
    ui->spinBox_V_start_N4_0_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_5 );
    ui->spinBox_V_start_N8_N4_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_6 );
    ui->spinBox_V_start_N10_N8_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_7 );
    ui->spinBox_V_start_N12_N10_3->setValue( cProcessData.V_Open_Start_N5_To_0.V_8 );

    ui->spinBox_V_open_12_10_3->setValue( cProcessData.V_Opening_N5_To_0.V_1 );
    ui->spinBox_V_open_8_10_3->setValue( cProcessData.V_Opening_N5_To_0.V_2 );
    ui->spinBox_V_open_4_8_3->setValue( cProcessData.V_Opening_N5_To_0.V_3 );
    ui->spinBox_V_open_0_4_3->setValue( cProcessData.V_Opening_N5_To_0.V_4 );
    ui->spinBox_V_open_N4_0_3->setValue( cProcessData.V_Opening_N5_To_0.V_5 );
    ui->spinBox_V_open_N8_N4_3->setValue( cProcessData.V_Opening_N5_To_0.V_6 );
    ui->spinBox_V_open_N10_N8_3->setValue( cProcessData.V_Opening_N5_To_0.V_7 );
    ui->spinBox_V_open_N12_N10_3->setValue( cProcessData.V_Opening_N5_To_0.V_8 );

    ui->spinBox_V_end_12_10_3->setValue( cProcessData.V_Open_End_N5_To_0.V_1 );
    ui->spinBox_V_end_8_10_3->setValue( cProcessData.V_Open_End_N5_To_0.V_2 );
    ui->spinBox_V_end_4_8_3->setValue( cProcessData.V_Open_End_N5_To_0.V_3 );
    ui->spinBox_V_end_0_4_3->setValue( cProcessData.V_Open_End_N5_To_0.V_4 );
    ui->spinBox_V_end_N4_0_3->setValue( cProcessData.V_Open_End_N5_To_0.V_5 );
    ui->spinBox_V_end_N8_N4_3->setValue( cProcessData.V_Open_End_N5_To_0.V_6 );
    ui->spinBox_V_end_N10_N8_3->setValue( cProcessData.V_Open_End_N5_To_0.V_7 );
    ui->spinBox_V_end_N12_N10_3->setValue( cProcessData.V_Open_End_N5_To_0.V_8 );

    ui->spinBox_V_start_close_12_10_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_1);
    ui->spinBox_V_start_close_8_10_3->setValue(cProcessData.V_Close_Start_N5_To_0.V_2);
    ui->spinBox_V_start_close_4_8_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_3);
    ui->spinBox_V_start_close_0_4_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_4);
    ui->spinBox_V_start_close_N4_0_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_5);
    ui->spinBox_V_start_close_N8_N4_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_6);
    ui->spinBox_V_start_close_N10_N8_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_7);
    ui->spinBox_V_start_close_N12_N10_3->setValue( cProcessData.V_Close_Start_N5_To_0.V_8);

    ui->spinBox_V_close_10_12_3->setValue( cProcessData.V_Closing_N5_To_0.V_1);
    ui->spinBox_V_close_8_10_3->setValue( cProcessData.V_Closing_N5_To_0.V_2);
    ui->spinBox_V_close_4_8_3->setValue( cProcessData.V_Closing_N5_To_0.V_3);
    ui->spinBox_V_close_0_4_3->setValue(cProcessData. V_Closing_N5_To_0.V_4);
    ui->spinBox_V_close_N4_0_3->setValue(cProcessData. V_Closing_N5_To_0.V_5);
    ui->spinBox_V_close_N8_N4_3->setValue( cProcessData.V_Closing_N5_To_0.V_6);
    ui->spinBox_V_close_N10_N8_3->setValue( cProcessData.V_Closing_N5_To_0.V_7);
    ui->spinBox_V_close_N12_N10_3->setValue( cProcessData.V_Closing_N5_To_0.V_8);

    ui->spinBox_V_End_Close_10_12_3->setValue( cProcessData.V_Close_End_N5_To_0.V_1);
    ui->spinBox_V_End_close_8_10_3->setValue( cProcessData.V_Close_End_N5_To_0.V_2);
    ui->spinBox_V_End_close_4_8_3->setValue( cProcessData.V_Close_End_N5_To_0.V_3);
    ui->spinBox_V_End_close_0_4_3->setValue( cProcessData.V_Close_End_N5_To_0.V_4);
    ui->spinBox_V_End_close_N4_0_3->setValue(cProcessData. V_Close_End_N5_To_0.V_5);
    ui->spinBox_V_End_close_N8_N4_3->setValue( cProcessData.V_Close_End_N5_To_0.V_6);
    ui->spinBox_V_End_close_N10_N8_3->setValue( cProcessData.V_Close_End_N5_To_0.V_7);
    ui->spinBox_V_End_close_N12_N10_3->setValue( cProcessData.V_Close_End_N5_To_0.V_8);
}


void MainWindow::UpdateSetting_Page5()
{
    qDebug()<<"UpdateSetting_Page5";
    ui->spinBox_V_start_12_10_4->setValue( cProcessData.V_Open_Start_0_To_5.V_1 );
    ui->spinBox_V_start_8_10_4->setValue( cProcessData.V_Open_Start_0_To_5.V_2 );
    ui->spinBox_V_start_4_8_4->setValue( cProcessData.V_Open_Start_0_To_5.V_3 );
    ui->spinBox_V_start_0_4_4->setValue( cProcessData.V_Open_Start_0_To_5.V_4 );
    ui->spinBox_V_start_N4_0_4->setValue( cProcessData.V_Open_Start_0_To_5.V_5 );
    ui->spinBox_V_start_N8_N4_4->setValue( cProcessData.V_Open_Start_0_To_5.V_6 );
    ui->spinBox_V_start_N10_N8_4->setValue( cProcessData.V_Open_Start_0_To_5.V_7 );
    ui->spinBox_V_start_N12_N10_4->setValue( cProcessData.V_Open_Start_0_To_5.V_8 );

    ui->spinBox_V_open_12_10_4->setValue( cProcessData.V_Opening_0_To_5.V_1 );
    ui->spinBox_V_open_8_10_4->setValue( cProcessData.V_Opening_0_To_5.V_2 );
    ui->spinBox_V_open_4_8_4->setValue( cProcessData.V_Opening_0_To_5.V_3 );
    ui->spinBox_V_open_0_4_4->setValue( cProcessData.V_Opening_0_To_5.V_4 );
    ui->spinBox_V_open_N4_0_4->setValue( cProcessData.V_Opening_0_To_5.V_5 );
    ui->spinBox_V_open_N8_N4_4->setValue( cProcessData.V_Opening_0_To_5.V_6 );
    ui->spinBox_V_open_N10_N8_4->setValue( cProcessData.V_Opening_0_To_5.V_7 );
    ui->spinBox_V_open_N12_N10_4->setValue( cProcessData.V_Opening_0_To_5.V_8 );

    ui->spinBox_V_end_12_10_4->setValue( cProcessData.V_Open_End_0_To_5.V_1 );
    ui->spinBox_V_end_8_10_4->setValue( cProcessData.V_Open_End_0_To_5.V_2 );
    ui->spinBox_V_end_4_8_4->setValue( cProcessData.V_Open_End_0_To_5.V_3 );
    ui->spinBox_V_end_0_4_4->setValue( cProcessData.V_Open_End_0_To_5.V_4 );
    ui->spinBox_V_end_N4_0_4->setValue( cProcessData.V_Open_End_0_To_5.V_5 );
    ui->spinBox_V_end_N8_N4_4->setValue( cProcessData.V_Open_End_0_To_5.V_6 );
    ui->spinBox_V_end_N10_N8_4->setValue( cProcessData.V_Open_End_0_To_5.V_7 );
    ui->spinBox_V_end_N12_N10_4->setValue( cProcessData.V_Open_End_0_To_5.V_8 );

    ui->spinBox_V_start_close_12_10_4->setValue( cProcessData.V_Close_Start_0_To_5.V_1);
    ui->spinBox_V_start_close_8_10_4->setValue(cProcessData.V_Close_Start_0_To_5.V_2);
    ui->spinBox_V_start_close_4_8_4->setValue( cProcessData.V_Close_Start_0_To_5.V_3);
    ui->spinBox_V_start_close_0_4_4->setValue( cProcessData.V_Close_Start_0_To_5.V_4);
    ui->spinBox_V_start_close_N4_0_4->setValue( cProcessData.V_Close_Start_0_To_5.V_5);
    ui->spinBox_V_start_close_N8_N4_4->setValue( cProcessData.V_Close_Start_0_To_5.V_6);
    ui->spinBox_V_start_close_N10_N8_4->setValue( cProcessData.V_Close_Start_0_To_5.V_7);
    ui->spinBox_V_start_close_N12_N10_4->setValue( cProcessData.V_Close_Start_0_To_5.V_8);

    ui->spinBox_V_close_10_12_4->setValue( cProcessData.V_Closing_0_To_5.V_1);
    ui->spinBox_V_close_8_10_4->setValue( cProcessData.V_Closing_0_To_5.V_2);
    ui->spinBox_V_close_4_8_4->setValue( cProcessData.V_Closing_0_To_5.V_3);
    ui->spinBox_V_close_0_4_4->setValue(cProcessData. V_Closing_0_To_5.V_4);
    ui->spinBox_V_close_N4_0_4->setValue(cProcessData. V_Closing_0_To_5.V_5);
    ui->spinBox_V_close_N8_N4_4->setValue( cProcessData.V_Closing_0_To_5.V_6);
    ui->spinBox_V_close_N10_N8_4->setValue( cProcessData.V_Closing_0_To_5.V_7);
    ui->spinBox_V_close_N12_N10_4->setValue( cProcessData.V_Closing_0_To_5.V_8);

    ui->spinBox_V_End_Close_10_12_4->setValue( cProcessData.V_Close_End_0_To_5.V_1);
    ui->spinBox_V_End_close_8_10_4->setValue( cProcessData.V_Close_End_0_To_5.V_2);
    ui->spinBox_V_End_close_4_8_4->setValue( cProcessData.V_Close_End_0_To_5.V_3);
    ui->spinBox_V_End_close_0_4_4->setValue( cProcessData.V_Close_End_0_To_5.V_4);
    ui->spinBox_V_End_close_N4_0_4->setValue(cProcessData. V_Close_End_0_To_5.V_5);
    ui->spinBox_V_End_close_N8_N4_4->setValue( cProcessData.V_Close_End_0_To_5.V_6);
    ui->spinBox_V_End_close_N10_N8_4->setValue( cProcessData.V_Close_End_0_To_5.V_7);
    ui->spinBox_V_End_close_N12_N10_4->setValue( cProcessData.V_Close_End_0_To_5.V_8);
}



void MainWindow::UpdateSetting_Page6()
{
    qDebug()<<"UpdateSetting_Page6";
    ui->spinBox_V_start_12_10_5->setValue( cProcessData.V_Open_Start_5_To_8.V_1 );
    ui->spinBox_V_start_8_10_5->setValue( cProcessData.V_Open_Start_5_To_8.V_2 );
    ui->spinBox_V_start_4_8_5->setValue( cProcessData.V_Open_Start_5_To_8.V_3 );
    ui->spinBox_V_start_0_4_5->setValue( cProcessData.V_Open_Start_5_To_8.V_4 );
    ui->spinBox_V_start_N4_0_5->setValue( cProcessData.V_Open_Start_5_To_8.V_5 );
    ui->spinBox_V_start_N8_N4_5->setValue( cProcessData.V_Open_Start_5_To_8.V_6 );
    ui->spinBox_V_start_N10_N8_5->setValue( cProcessData.V_Open_Start_5_To_8.V_7 );
    ui->spinBox_V_start_N12_N10_5->setValue( cProcessData.V_Open_Start_5_To_8.V_8 );

    ui->spinBox_V_open_12_10_5->setValue( cProcessData.V_Opening_5_To_8.V_1 );
    ui->spinBox_V_open_8_10_5->setValue( cProcessData.V_Opening_5_To_8.V_2 );
    ui->spinBox_V_open_4_8_5->setValue( cProcessData.V_Opening_5_To_8.V_3 );
    ui->spinBox_V_open_0_4_5->setValue( cProcessData.V_Opening_5_To_8.V_4 );
    ui->spinBox_V_open_N4_0_5->setValue( cProcessData.V_Opening_5_To_8.V_5 );
    ui->spinBox_V_open_N8_N4_5->setValue( cProcessData.V_Opening_5_To_8.V_6 );
    ui->spinBox_V_open_N10_N8_5->setValue( cProcessData.V_Opening_5_To_8.V_7 );
    ui->spinBox_V_open_N12_N10_5->setValue( cProcessData.V_Opening_5_To_8.V_8 );

    ui->spinBox_V_end_12_10_5->setValue( cProcessData.V_Open_End_5_To_8.V_1 );
    ui->spinBox_V_end_8_10_5->setValue( cProcessData.V_Open_End_5_To_8.V_2 );
    ui->spinBox_V_end_4_8_5->setValue( cProcessData.V_Open_End_5_To_8.V_3 );
    ui->spinBox_V_end_0_4_5->setValue( cProcessData.V_Open_End_5_To_8.V_4 );
    ui->spinBox_V_end_N4_0_5->setValue( cProcessData.V_Open_End_5_To_8.V_5 );
    ui->spinBox_V_end_N8_N4_5->setValue( cProcessData.V_Open_End_5_To_8.V_6 );
    ui->spinBox_V_end_N10_N8_5->setValue( cProcessData.V_Open_End_5_To_8.V_7 );
    ui->spinBox_V_end_N12_N10_5->setValue( cProcessData.V_Open_End_5_To_8.V_8 );

    ui->spinBox_V_start_close_12_10_5->setValue( cProcessData.V_Close_Start_5_To_8.V_1);
    ui->spinBox_V_start_close_8_10_5->setValue(cProcessData.V_Close_Start_5_To_8.V_2);
    ui->spinBox_V_start_close_4_8_5->setValue( cProcessData.V_Close_Start_5_To_8.V_3);
    ui->spinBox_V_start_close_0_4_5->setValue( cProcessData.V_Close_Start_5_To_8.V_4);
    ui->spinBox_V_start_close_N4_0_5->setValue( cProcessData.V_Close_Start_5_To_8.V_5);
    ui->spinBox_V_start_close_N8_N4_5->setValue( cProcessData.V_Close_Start_5_To_8.V_6);
    ui->spinBox_V_start_close_N10_N8_5->setValue( cProcessData.V_Close_Start_5_To_8.V_7);
    ui->spinBox_V_start_close_N12_N10_5->setValue( cProcessData.V_Close_Start_5_To_8.V_8);

    ui->spinBox_V_close_10_12_5->setValue( cProcessData.V_Closing_5_To_8.V_1);
    ui->spinBox_V_close_8_10_5->setValue( cProcessData.V_Closing_5_To_8.V_2);
    ui->spinBox_V_close_4_8_5->setValue( cProcessData.V_Closing_5_To_8.V_3);
    ui->spinBox_V_close_0_4_5->setValue(cProcessData. V_Closing_5_To_8.V_4);
    ui->spinBox_V_close_N4_0_5->setValue(cProcessData. V_Closing_5_To_8.V_5);
    ui->spinBox_V_close_N8_N4_5->setValue( cProcessData.V_Closing_5_To_8.V_6);
    ui->spinBox_V_close_N10_N8_5->setValue( cProcessData.V_Closing_5_To_8.V_7);
    ui->spinBox_V_close_N12_N10_5->setValue( cProcessData.V_Closing_5_To_8.V_8);

    ui->spinBox_V_End_Close_10_12_5->setValue( cProcessData.V_Close_End_5_To_8.V_1);
    ui->spinBox_V_End_close_8_10_5->setValue( cProcessData.V_Close_End_5_To_8.V_2);
    ui->spinBox_V_End_close_4_8_5->setValue( cProcessData.V_Close_End_5_To_8.V_3);
    ui->spinBox_V_End_close_0_4_5->setValue( cProcessData.V_Close_End_5_To_8.V_4);
    ui->spinBox_V_End_close_N4_0_5->setValue(cProcessData. V_Close_End_5_To_8.V_5);
    ui->spinBox_V_End_close_N8_N4_5->setValue( cProcessData.V_Close_End_5_To_8.V_6);
    ui->spinBox_V_End_close_N10_N8_5->setValue( cProcessData.V_Close_End_5_To_8.V_7);
    ui->spinBox_V_End_close_N12_N10_5->setValue( cProcessData.V_Close_End_5_To_8.V_8);
}

void MainWindow::UpdateSetting_Page7()
{
    qDebug()<<"UpdateSetting_Page7";
    ui->spinBox_V_start_12_10_6->setValue( cProcessData.V_Open_Start_8_To_10.V_1 );
    ui->spinBox_V_start_8_10_6->setValue( cProcessData.V_Open_Start_8_To_10.V_2 );
    ui->spinBox_V_start_4_8_6->setValue( cProcessData.V_Open_Start_8_To_10.V_3 );
    ui->spinBox_V_start_0_4_6->setValue( cProcessData.V_Open_Start_8_To_10.V_4 );
    ui->spinBox_V_start_N4_0_6->setValue( cProcessData.V_Open_Start_8_To_10.V_5 );
    ui->spinBox_V_start_N8_N4_6->setValue( cProcessData.V_Open_Start_8_To_10.V_6 );
    ui->spinBox_V_start_N10_N8_6->setValue( cProcessData.V_Open_Start_8_To_10.V_7 );
    ui->spinBox_V_start_N12_N10_6->setValue( cProcessData.V_Open_Start_8_To_10.V_8 );

    ui->spinBox_V_open_12_10_6->setValue( cProcessData.V_Opening_8_To_10.V_1 );
    ui->spinBox_V_open_8_10_6->setValue( cProcessData.V_Opening_8_To_10.V_2 );
    ui->spinBox_V_open_4_8_6->setValue( cProcessData.V_Opening_8_To_10.V_3 );
    ui->spinBox_V_open_0_4_6->setValue( cProcessData.V_Opening_8_To_10.V_4 );
    ui->spinBox_V_open_N4_0_6->setValue( cProcessData.V_Opening_8_To_10.V_5 );
    ui->spinBox_V_open_N8_N4_6->setValue( cProcessData.V_Opening_8_To_10.V_6 );
    ui->spinBox_V_open_N10_N8_6->setValue( cProcessData.V_Opening_8_To_10.V_7 );
    ui->spinBox_V_open_N12_N10_6->setValue( cProcessData.V_Opening_8_To_10.V_8 );

    ui->spinBox_V_end_12_10_6->setValue( cProcessData.V_Open_End_8_To_10.V_1 );
    ui->spinBox_V_end_8_10_6->setValue( cProcessData.V_Open_End_8_To_10.V_2 );
    ui->spinBox_V_end_4_8_6->setValue( cProcessData.V_Open_End_8_To_10.V_3 );
    ui->spinBox_V_end_0_4_6->setValue( cProcessData.V_Open_End_8_To_10.V_4 );
    ui->spinBox_V_end_N4_0_6->setValue( cProcessData.V_Open_End_8_To_10.V_5 );
    ui->spinBox_V_end_N8_N4_6->setValue( cProcessData.V_Open_End_8_To_10.V_6 );
    ui->spinBox_V_end_N10_N8_6->setValue( cProcessData.V_Open_End_8_To_10.V_7 );
    ui->spinBox_V_end_N12_N10_6->setValue( cProcessData.V_Open_End_8_To_10.V_8 );

    ui->spinBox_V_start_close_12_10_6->setValue( cProcessData.V_Close_Start_8_To_10.V_1);
    ui->spinBox_V_start_close_8_10_6->setValue(cProcessData.V_Close_Start_8_To_10.V_2);
    ui->spinBox_V_start_close_4_8_6->setValue( cProcessData.V_Close_Start_8_To_10.V_3);
    ui->spinBox_V_start_close_0_4_6->setValue( cProcessData.V_Close_Start_8_To_10.V_4);
    ui->spinBox_V_start_close_N4_0_6->setValue( cProcessData.V_Close_Start_8_To_10.V_5);
    ui->spinBox_V_start_close_N8_N4_6->setValue( cProcessData.V_Close_Start_8_To_10.V_6);
    ui->spinBox_V_start_close_N10_N8_6->setValue( cProcessData.V_Close_Start_8_To_10.V_7);
    ui->spinBox_V_start_close_N12_N10_6->setValue( cProcessData.V_Close_Start_8_To_10.V_8);

    ui->spinBox_V_close_10_12_6->setValue( cProcessData.V_Closing_8_To_10.V_1);
    ui->spinBox_V_close_8_10_6->setValue( cProcessData.V_Closing_8_To_10.V_2);
    ui->spinBox_V_close_4_8_6->setValue( cProcessData.V_Closing_8_To_10.V_3);
    ui->spinBox_V_close_0_4_6->setValue(cProcessData. V_Closing_8_To_10.V_4);
    ui->spinBox_V_close_N4_0_6->setValue(cProcessData. V_Closing_8_To_10.V_5);
    ui->spinBox_V_close_N8_N4_6->setValue( cProcessData.V_Closing_8_To_10.V_6);
    ui->spinBox_V_close_N10_N8_6->setValue( cProcessData.V_Closing_8_To_10.V_7);
    ui->spinBox_V_close_N12_N10_6->setValue( cProcessData.V_Closing_8_To_10.V_8);

    ui->spinBox_V_End_Close_10_12_6->setValue( cProcessData.V_Close_End_8_To_10.V_1);
    ui->spinBox_V_End_close_8_10_6->setValue( cProcessData.V_Close_End_8_To_10.V_2);
    ui->spinBox_V_End_close_4_8_6->setValue( cProcessData.V_Close_End_8_To_10.V_3);
    ui->spinBox_V_End_close_0_4_6->setValue( cProcessData.V_Close_End_8_To_10.V_4);
    ui->spinBox_V_End_close_N4_0_6->setValue(cProcessData. V_Close_End_8_To_10.V_5);
    ui->spinBox_V_End_close_N8_N4_6->setValue( cProcessData.V_Close_End_8_To_10.V_6);
    ui->spinBox_V_End_close_N10_N8_6->setValue( cProcessData.V_Close_End_8_To_10.V_7);
    ui->spinBox_V_End_close_N12_N10_6->setValue( cProcessData.V_Close_End_8_To_10.V_8);
}

void MainWindow::UpdateSetting_Page8()
{
    qDebug()<<"UpdateSetting_Page8";
    ui->spinBox_V_start_12_10_7->setValue( cProcessData.V_Open_Start_10_To_12.V_1 );
    ui->spinBox_V_start_8_10_7->setValue( cProcessData.V_Open_Start_10_To_12.V_2 );
    ui->spinBox_V_start_4_8_7->setValue( cProcessData.V_Open_Start_10_To_12.V_3 );
    ui->spinBox_V_start_0_4_7->setValue( cProcessData.V_Open_Start_10_To_12.V_4 );
    ui->spinBox_V_start_N4_0_7->setValue( cProcessData.V_Open_Start_10_To_12.V_5 );
    ui->spinBox_V_start_N8_N4_7->setValue( cProcessData.V_Open_Start_10_To_12.V_6 );
    ui->spinBox_V_start_N10_N8_7->setValue( cProcessData.V_Open_Start_10_To_12.V_7 );
    ui->spinBox_V_start_N12_N10_7->setValue( cProcessData.V_Open_Start_10_To_12.V_8 );

    ui->spinBox_V_open_12_10_7->setValue( cProcessData.V_Opening_10_To_12.V_1 );
    ui->spinBox_V_open_8_10_7->setValue( cProcessData.V_Opening_10_To_12.V_2 );
    ui->spinBox_V_open_4_8_7->setValue( cProcessData.V_Opening_10_To_12.V_3 );
    ui->spinBox_V_open_0_4_7->setValue( cProcessData.V_Opening_10_To_12.V_4 );
    ui->spinBox_V_open_N4_0_7->setValue( cProcessData.V_Opening_10_To_12.V_5 );
    ui->spinBox_V_open_N8_N4_7->setValue( cProcessData.V_Opening_10_To_12.V_6 );
    ui->spinBox_V_open_N10_N8_7->setValue( cProcessData.V_Opening_10_To_12.V_7 );
    ui->spinBox_V_open_N12_N10_7->setValue( cProcessData.V_Opening_10_To_12.V_8 );

    ui->spinBox_V_end_12_10_7->setValue( cProcessData.V_Open_End_10_To_12.V_1 );
    ui->spinBox_V_end_8_10_7->setValue( cProcessData.V_Open_End_10_To_12.V_2 );
    ui->spinBox_V_end_4_8_7->setValue( cProcessData.V_Open_End_10_To_12.V_3 );
    ui->spinBox_V_end_0_4_7->setValue( cProcessData.V_Open_End_10_To_12.V_4 );
    ui->spinBox_V_end_N4_0_7->setValue( cProcessData.V_Open_End_10_To_12.V_5 );
    ui->spinBox_V_end_N8_N4_7->setValue( cProcessData.V_Open_End_10_To_12.V_6 );
    ui->spinBox_V_end_N10_N8_7->setValue( cProcessData.V_Open_End_10_To_12.V_7 );
    ui->spinBox_V_end_N12_N10_7->setValue( cProcessData.V_Open_End_10_To_12.V_8 );

    ui->spinBox_V_start_close_12_10_7->setValue( cProcessData.V_Close_Start_10_To_12.V_1);
    ui->spinBox_V_start_close_8_10_7->setValue(cProcessData.V_Close_Start_10_To_12.V_2);
    ui->spinBox_V_start_close_4_8_7->setValue( cProcessData.V_Close_Start_10_To_12.V_3);
    ui->spinBox_V_start_close_0_4_7->setValue( cProcessData.V_Close_Start_10_To_12.V_4);
    ui->spinBox_V_start_close_N4_0_7->setValue( cProcessData.V_Close_Start_10_To_12.V_5);
    ui->spinBox_V_start_close_N8_N4_7->setValue( cProcessData.V_Close_Start_10_To_12.V_6);
    ui->spinBox_V_start_close_N10_N8_7->setValue( cProcessData.V_Close_Start_10_To_12.V_7);
    ui->spinBox_V_start_close_N12_N10_7->setValue( cProcessData.V_Close_Start_10_To_12.V_8);

    ui->spinBox_V_close_10_12_7->setValue( cProcessData.V_Closing_10_To_12.V_1);
    ui->spinBox_V_close_8_10_7->setValue( cProcessData.V_Closing_10_To_12.V_2);
    ui->spinBox_V_close_4_8_7->setValue( cProcessData.V_Closing_10_To_12.V_3);
    ui->spinBox_V_close_0_4_7->setValue(cProcessData. V_Closing_10_To_12.V_4);
    ui->spinBox_V_close_N4_0_7->setValue(cProcessData. V_Closing_10_To_12.V_5);
    ui->spinBox_V_close_N8_N4_7->setValue( cProcessData.V_Closing_10_To_12.V_6);
    ui->spinBox_V_close_N10_N8_7->setValue( cProcessData.V_Closing_10_To_12.V_7);
    ui->spinBox_V_close_N12_N10_7->setValue( cProcessData.V_Closing_10_To_12.V_8);

    ui->spinBox_V_End_Close_10_12_7->setValue( cProcessData.V_Close_End_10_To_12.V_1);
    ui->spinBox_V_End_close_8_10_7->setValue( cProcessData.V_Close_End_10_To_12.V_2);
    ui->spinBox_V_End_close_4_8_7->setValue( cProcessData.V_Close_End_10_To_12.V_3);
    ui->spinBox_V_End_close_0_4_7->setValue( cProcessData.V_Close_End_10_To_12.V_4);
    ui->spinBox_V_End_close_N4_0_7->setValue(cProcessData. V_Close_End_10_To_12.V_5);
    ui->spinBox_V_End_close_N8_N4_7->setValue( cProcessData.V_Close_End_10_To_12.V_6);
    ui->spinBox_V_End_close_N10_N8_7->setValue( cProcessData.V_Close_End_10_To_12.V_7);
    ui->spinBox_V_End_close_N12_N10_7->setValue( cProcessData.V_Close_End_10_To_12.V_8);
}


void MainWindow::UpdateSetting_Page_Test_Pitch()
{
    qDebug()<<"UpdateSetting_Page_Test_Pitch";
    ui->spinBox_V_start_12->setValue( cProcessData.V_Open_Start_Test_Pitch.V_1 );
    ui->spinBox_V_start_10to12->setValue( cProcessData.V_Open_Start_Test_Pitch.V_2 );
    ui->spinBox_V_start_8to10->setValue( cProcessData.V_Open_Start_Test_Pitch.V_3 );
    ui->spinBox_V_start_N8to8->setValue( cProcessData.V_Open_Start_Test_Pitch.V_4 );
    ui->spinBox_V_start_N10toN8->setValue( cProcessData.V_Open_Start_Test_Pitch.V_5 );
    ui->spinBox_V_start_N12toN10->setValue( cProcessData.V_Open_Start_Test_Pitch.V_6 );
    ui->spinBox_V_start_N12->setValue( cProcessData.V_Open_Start_Test_Pitch.V_7 );
    ui->spinBox_V_start_N12_2->setValue( cProcessData.V_Open_Start_Test_Pitch.V_8 );

    ui->spinBox_V_open_12->setValue( cProcessData.V_Opening_Test_Pitch.V_1 );
    ui->spinBox_V_open_10to12->setValue( cProcessData.V_Opening_Test_Pitch.V_2 );
    ui->spinBox_V_open_8to10->setValue( cProcessData.V_Opening_Test_Pitch.V_3 );
    ui->spinBox_V_open_N8to8->setValue( cProcessData.V_Opening_Test_Pitch.V_4 );
    ui->spinBox_V_open_N10toN8->setValue( cProcessData.V_Opening_Test_Pitch.V_5 );
    ui->spinBox_V_open_N12toN10->setValue( cProcessData.V_Opening_Test_Pitch.V_6 );
    ui->spinBox_V_open_N12->setValue( cProcessData.V_Opening_Test_Pitch.V_7 );
    ui->spinBox_V_open_N12_2->setValue( cProcessData.V_Opening_Test_Pitch.V_8 );

    ui->spinBox_V_end_12->setValue( cProcessData.V_Open_End_Test_Pitch.V_1 );
    ui->spinBox_V_end_10to12->setValue( cProcessData.V_Open_End_Test_Pitch.V_2 );
    ui->spinBox_V_end_8to10->setValue( cProcessData.V_Open_End_Test_Pitch.V_3 );
    ui->spinBox_V_end_N8to8->setValue( cProcessData.V_Open_End_Test_Pitch.V_4 );
    ui->spinBox_V_end_N10toN8->setValue( cProcessData.V_Open_End_Test_Pitch.V_5 );
    ui->spinBox_V_end_N12toN10->setValue( cProcessData.V_Open_End_Test_Pitch.V_6 );
    ui->spinBox_V_end_N12->setValue( cProcessData.V_Open_End_Test_Pitch.V_7 );
    ui->spinBox_V_end_N12_2->setValue( cProcessData.V_Open_End_Test_Pitch.V_8 );

    ui->spinBox_V_start_close_12->setValue( cProcessData.V_Close_Start_Test_Pitch.V_1 );
    ui->spinBox_V_start_close_10to12->setValue( cProcessData.V_Close_Start_Test_Pitch.V_2 );
    ui->spinBox_V_start_close_8to10->setValue( cProcessData.V_Close_Start_Test_Pitch.V_3 );
    ui->spinBox_V_start_close_N8to8->setValue( cProcessData.V_Close_Start_Test_Pitch.V_4 );
    ui->spinBox_V_start_close_N10toN8->setValue( cProcessData.V_Close_Start_Test_Pitch.V_5 );
    ui->spinBox_V_start_close_N12toN10->setValue( cProcessData.V_Close_Start_Test_Pitch.V_6 );
    ui->spinBox_V_start_close_N12->setValue( cProcessData.V_Close_Start_Test_Pitch.V_7 );
    ui->spinBox_V_start_close_N12_2->setValue( cProcessData.V_Close_Start_Test_Pitch.V_8 );

    ui->spinBox_V_close_12->setValue( cProcessData.V_Closing_Test_Pitch.V_1 );
    ui->spinBox_V_close_10to12->setValue( cProcessData.V_Closing_Test_Pitch.V_2 );
    ui->spinBox_V_close_8to10->setValue( cProcessData.V_Closing_Test_Pitch.V_3 );
    ui->spinBox_V_close_N8to8->setValue( cProcessData.V_Closing_Test_Pitch.V_4 );
    ui->spinBox_V_close_N10toN8->setValue( cProcessData.V_Closing_Test_Pitch.V_5 );
    ui->spinBox_V_close_N12toN10->setValue( cProcessData.V_Closing_Test_Pitch.V_6 );
    ui->spinBox_V_close_N12->setValue( cProcessData.V_Closing_Test_Pitch.V_7 );
    ui->spinBox_V_close_N12_2->setValue( cProcessData.V_Closing_Test_Pitch.V_8 );

    ui->spinBox_V_End_Close_12->setValue( cProcessData.V_Close_End_Test_Pitch.V_1 );
    ui->spinBox_V_End_close_10to12->setValue( cProcessData.V_Close_End_Test_Pitch.V_2 );
    ui->spinBox_V_End_close_8to10->setValue( cProcessData.V_Close_End_Test_Pitch.V_3 );
    ui->spinBox_V_End_close_N8to8->setValue( cProcessData.V_Close_End_Test_Pitch.V_4 );
    ui->spinBox_V_End_close_N10toN8->setValue( cProcessData.V_Close_End_Test_Pitch.V_5 );
    ui->spinBox_V_End_close_N12toN10->setValue( cProcessData.V_Close_End_Test_Pitch.V_6 );
    ui->spinBox_V_End_close_N12->setValue( cProcessData.V_Close_End_Test_Pitch.V_7 );
    ui->spinBox_V_End_close_N12_2->setValue( cProcessData.V_Close_End_Test_Pitch.V_8 );

    ui->spinBox_Unlatch_Time_12->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[0] );
    ui->spinBox_Unlatch_Time_9to12->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[1] );
    ui->spinBox_Unlatch_Time_5to9->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[2] );
    ui->spinBox_Unlatch_Time_0to5->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[3] );
    ui->spinBox_Unlatch_Time_N5toN0->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[4] );
    ui->spinBox_Unlatch_Time_N9toN5->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[5] );
    ui->spinBox_Unlatch_Time_N12toN9->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[6] );
    ui->spinBox_Unlatch_Time_N12->setValue( cProcessData.Time_Pull_Door_Latch_Pitch[7] );
}


void MainWindow::UpdateSetting_Page_Test_Nose()
{
    qDebug()<<"UpdateSetting_Page_Test_Nose";
    ui->spinBox_V_start_Nose_12->setValue( cProcessData.V_Open_Start_Test_Nose.V_1 );
    ui->spinBox_V_start_Nose_10to12->setValue( cProcessData.V_Open_Start_Test_Nose.V_2 );
    ui->spinBox_V_start_Nose_8to10->setValue( cProcessData.V_Open_Start_Test_Nose.V_3 );
    ui->spinBox_V_start_Nose_N8to8->setValue( cProcessData.V_Open_Start_Test_Nose.V_4 );
    ui->spinBox_V_start_Nose_N10toN8->setValue( cProcessData.V_Open_Start_Test_Nose.V_5 );
    ui->spinBox_V_start_Nose_N12toN10->setValue( cProcessData.V_Open_Start_Test_Nose.V_6 );
    ui->spinBox_V_start_Nose_N12->setValue( cProcessData.V_Open_Start_Test_Nose.V_7 );
    ui->spinBox_V_start_Nose_N12_2->setValue( cProcessData.V_Open_Start_Test_Nose.V_8 );

    ui->spinBox_V_open_Nose_12->setValue( cProcessData.V_Opening_Test_Nose.V_1 );
    ui->spinBox_V_open_Nose_10to12->setValue( cProcessData.V_Opening_Test_Nose.V_2 );
    ui->spinBox_V_open_Nose_8to10->setValue( cProcessData.V_Opening_Test_Nose.V_3 );
    ui->spinBox_V_open_Nose_N8to8->setValue( cProcessData.V_Opening_Test_Nose.V_4 );
    ui->spinBox_V_open_Nose_N10toN8->setValue( cProcessData.V_Opening_Test_Nose.V_5 );
    ui->spinBox_V_open_Nose_N12toN10->setValue( cProcessData.V_Opening_Test_Nose.V_6 );
    ui->spinBox_V_open_Nose_N12->setValue( cProcessData.V_Opening_Test_Nose.V_7 );
    ui->spinBox_V_open_Nose_N12_2->setValue( cProcessData.V_Opening_Test_Nose.V_8 );

    ui->spinBox_V_end_Nose_12->setValue( cProcessData.V_Open_End_Test_Nose.V_1 );
    ui->spinBox_V_end_Nose_10to12->setValue( cProcessData.V_Open_End_Test_Nose.V_2 );
    ui->spinBox_V_end_Nose_8to10->setValue( cProcessData.V_Open_End_Test_Nose.V_3 );
    ui->spinBox_V_end_Nose_N8to8->setValue( cProcessData.V_Open_End_Test_Nose.V_4 );
    ui->spinBox_V_end_Nose_N10toN8->setValue( cProcessData.V_Open_End_Test_Nose.V_5 );
    ui->spinBox_V_end_Nose_N12toN10->setValue( cProcessData.V_Open_End_Test_Nose.V_6 );
    ui->spinBox_V_end_Nose_N12->setValue( cProcessData.V_Open_End_Test_Nose.V_7 );
    ui->spinBox_V_end_Nose_N12_2->setValue( cProcessData.V_Open_End_Test_Nose.V_8 );

    ui->spinBox_V_start_Nose_close_12->setValue( cProcessData.V_Close_Start_Test_Nose.V_1 );
    ui->spinBox_V_start_Nose_close_10to12->setValue( cProcessData.V_Close_Start_Test_Nose.V_2 );
    ui->spinBox_V_start_Nose_close_8to10->setValue( cProcessData.V_Close_Start_Test_Nose.V_3 );
    ui->spinBox_V_start_Nose_close_N8to8->setValue( cProcessData.V_Close_Start_Test_Nose.V_4 );
    ui->spinBox_V_start_Nose_close_N10toN8->setValue( cProcessData.V_Close_Start_Test_Nose.V_5 );
    ui->spinBox_V_start_Nose_close_N12toN10->setValue( cProcessData.V_Close_Start_Test_Nose.V_6 );
    ui->spinBox_V_start_Nose_close_N12->setValue( cProcessData.V_Close_Start_Test_Nose.V_7 );
    ui->spinBox_V_start_Nose_close_N12_2->setValue( cProcessData.V_Close_Start_Test_Nose.V_8 );

    ui->spinBox_V_close_Nose_12->setValue( cProcessData.V_Closing_Test_Nose.V_1 );
    ui->spinBox_V_close_Nose_10to12->setValue( cProcessData.V_Closing_Test_Nose.V_2 );
    ui->spinBox_V_close_Nose_8to10->setValue( cProcessData.V_Closing_Test_Nose.V_3 );
    ui->spinBox_V_close_Nose_N8to8->setValue( cProcessData.V_Closing_Test_Nose.V_4 );
    ui->spinBox_V_close_Nose_N10toN8->setValue( cProcessData.V_Closing_Test_Nose.V_5 );
    ui->spinBox_V_close_Nose_N12toN10->setValue( cProcessData.V_Closing_Test_Nose.V_6 );
    ui->spinBox_V_close_Nose_N12->setValue( cProcessData.V_Closing_Test_Nose.V_7 );
    ui->spinBox_V_close_Nose_N12_2->setValue( cProcessData.V_Closing_Test_Nose.V_8 );

    ui->spinBox_V_End_Close_Nose_12->setValue( cProcessData.V_Close_End_Test_Nose.V_1 );
    ui->spinBox_V_End_Close_Nose_10to12->setValue( cProcessData.V_Close_End_Test_Nose.V_2 );
    ui->spinBox_V_End_Close_Nose_8to10->setValue( cProcessData.V_Close_End_Test_Nose.V_3 );
    ui->spinBox_V_End_Close_Nose_N8to8->setValue( cProcessData.V_Close_End_Test_Nose.V_4 );
    ui->spinBox_V_End_Close_Nose_N10toN8->setValue( cProcessData.V_Close_End_Test_Nose.V_5 );
    ui->spinBox_V_End_Close_Nose_N12toN10->setValue( cProcessData.V_Close_End_Test_Nose.V_6 );
    ui->spinBox_V_End_Close_Nose_N12->setValue( cProcessData.V_Close_End_Test_Nose.V_7 );
    ui->spinBox_V_End_Close_Nose_N12_2->setValue( cProcessData.V_Close_End_Test_Nose.V_8 );

    ui->spinBox_Unlatch_Time_Nose_12->setValue( cProcessData.Time_Pull_Door_Latch_Nose[0] );
    ui->spinBox_Unlatch_Time_Nose_9to12->setValue( cProcessData.Time_Pull_Door_Latch_Nose[1] );
    ui->spinBox_Unlatch_Time_Nose_5to9->setValue( cProcessData.Time_Pull_Door_Latch_Nose[2] );
    ui->spinBox_Unlatch_Time_Nose_0to5->setValue( cProcessData.Time_Pull_Door_Latch_Nose[3] );
    ui->spinBox_Unlatch_Time_Nose_N5toN0->setValue( cProcessData.Time_Pull_Door_Latch_Nose[4] );
    ui->spinBox_Unlatch_Time_Nose_N9toN5->setValue( cProcessData.Time_Pull_Door_Latch_Nose[5] );
    ui->spinBox_Unlatch_Time_Nose_N12toN9->setValue( cProcessData.Time_Pull_Door_Latch_Nose[6] );
    ui->spinBox_Unlatch_Time_Nose_N12->setValue( cProcessData.Time_Pull_Door_Latch_Nose[7] );

}

void MainWindow::on_chk_autocycle_stateChanged(int arg1)
{
    int waittime= ui->spinBox_CycleTime->value();
    QString str_value = "#A:"+ QString("%1").arg(waittime, 3, 10, QChar('0'));
    if (serial->isOpen() == false)
        return;

    if (ui->chk_autocycle->isChecked())
    {
        QByteArray str_send;//=str_value.toUtf8() ;
        str_send +=str_value;
        str_send +=";\r";
        serial->write(str_send);
        qDebug()<<str_send;
        ui->lbl_cycleInterval->setVisible(true);
    }
    else
    {
        serial->write("#A:000;\r");
    }
    ui->lbl_cycleInterval->setVisible(ui->chk_autocycle->isChecked());
    ui->spinBox_CycleTime->setVisible(ui->chk_autocycle->isChecked());
}


void MainWindow::on_Bnt_Next_Page_clicked()
{
    m_pageindex++;
    if (m_pageindex>=MAXPAGE)
        m_pageindex = 0;
    ui->stackedWidget ->setCurrentIndex(9);
}

void MainWindow::on_Bnt_Next_Page_2_clicked()
{
    ui->stackedWidget ->setCurrentIndex(2);
}

void MainWindow::on_Bnt_Next_Page_4_clicked()
{
    ui->stackedWidget ->setCurrentIndex(3);
}
void MainWindow::on_Bnt_Next_Page_5_clicked()
{
    ui->stackedWidget ->setCurrentIndex(4);
}
void MainWindow::on_spinBox_CycleTime_valueChanged(const QString &arg1)
{
    int waittime= ui->spinBox_CycleTime->value();
    QString str_value = "#A:"+ QString("%1").arg(waittime, 3, 10, QChar('0'));
    if (serial->isOpen() == false)
        return;

    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=str_value;
    str_send +=";\r";
    serial->write(str_send);
    qDebug()<<str_send;
}


void MainWindow::on_spinBox_V_start_12_10_editingFinished()
{
    //qDebug()<<"Buttondown="<<ui->spinBox_V_start_12_10->value();
    downloadtoboard(1, 0, 0, ui->spinBox_V_start_12_10->value());
}

void MainWindow::on_spinBox_V_start_8_10_editingFinished()
{
    downloadtoboard(1, 1, 0, ui->spinBox_V_start_8_10->value());
}

void MainWindow::on_spinBox_V_start_4_8_editingFinished()
{
    downloadtoboard(1, 2, 0, ui->spinBox_V_start_4_8->value());
}

void MainWindow::on_spinBox_V_start_0_4_editingFinished()
{
    downloadtoboard(1, 3, 0, ui->spinBox_V_start_0_4->value());
}

void MainWindow::on_spinBox_V_start_N4_0_editingFinished()
{
    downloadtoboard(1, 4, 0, ui->spinBox_V_start_N4_0->value());
}

void MainWindow::on_spinBox_V_start_N8_N4_editingFinished()
{
    downloadtoboard(1, 5, 0, ui->spinBox_V_start_N8_N4->value());
}

void MainWindow::on_spinBox_V_start_N10_N8_editingFinished()
{
    downloadtoboard(1, 6, 0, ui->spinBox_V_start_N10_N8->value());
}

void MainWindow::on_spinBox_V_start_N12_N10_editingFinished()
{
    downloadtoboard(1, 7, 0, ui->spinBox_V_start_N12_N10->value());
}


void MainWindow::on_spinBox_V_open_12_10_editingFinished()
{
    downloadtoboard(2, 0, 0, ui->spinBox_V_open_12_10->value());
}

void MainWindow::on_spinBox_V_open_8_10_editingFinished()
{
    downloadtoboard(2, 1, 0, ui->spinBox_V_open_8_10->value());
}

void MainWindow::on_spinBox_V_open_4_8_editingFinished()
{
    downloadtoboard(2, 2, 0, ui->spinBox_V_open_4_8->value());
}

void MainWindow::on_spinBox_V_open_0_4_editingFinished()
{
    downloadtoboard(1, 3, 0, ui->spinBox_V_open_0_4->value());
}

void MainWindow::on_spinBox_V_open_N4_0_editingFinished()
{
    downloadtoboard(2, 4, 0, ui->spinBox_V_open_N4_0->value());
}

void MainWindow::on_spinBox_V_open_N8_N4_editingFinished()
{
    downloadtoboard(2, 5, 0, ui->spinBox_V_open_N8_N4->value());
}

void MainWindow::on_spinBox_V_open_N10_N8_editingFinished()
{
    downloadtoboard(2, 6, 0, ui->spinBox_V_open_N10_N8->value());
}

void MainWindow::on_spinBox_V_open_N12_N10_editingFinished()
{
    downloadtoboard(2, 7, 0, ui->spinBox_V_open_N12_N10->value());
}

void MainWindow::on_spinBox_V_end_12_10_editingFinished()
{
    downloadtoboard(3, 0, 0, ui->spinBox_V_end_12_10->value());
}

void MainWindow::on_spinBox_V_end_8_10_editingFinished()
{
    downloadtoboard(3, 1, 0, ui->spinBox_V_end_8_10->value());
}

void MainWindow::on_spinBox_V_end_4_8_editingFinished()
{
    downloadtoboard(3, 2, 0, ui->spinBox_V_end_4_8->value());
}

void MainWindow::on_spinBox_V_end_0_4_editingFinished()
{
    downloadtoboard(3, 3, 0, ui->spinBox_V_end_0_4->value());
}

void MainWindow::on_spinBox_V_end_N4_0_editingFinished()
{
    downloadtoboard(3, 4, 0, ui->spinBox_V_end_N4_0->value());
}

void MainWindow::on_spinBox_V_end_N8_N4_editingFinished()
{
    downloadtoboard(3, 5, 0, ui->spinBox_V_end_N8_N4->value());
}

void MainWindow::on_spinBox_V_end_N10_N8_editingFinished()
{
    downloadtoboard(3, 6, 0, ui->spinBox_V_end_N10_N8->value());
}

void MainWindow::on_spinBox_V_end_N12_N10_editingFinished()
{
    downloadtoboard(3, 7, 0, ui->spinBox_V_end_N12_N10->value());
}

void MainWindow::on_spinBox_V_start_close_12_10_editingFinished()
{
    downloadtoboard(5, 0, 0, ui->spinBox_V_start_close_12_10->value());
}

void MainWindow::on_spinBox_V_start_close_8_10_editingFinished()
{
    downloadtoboard(5, 1, 0, ui->spinBox_V_close_8_10->value());
}

void MainWindow::on_spinBox_V_start_close_4_8_editingFinished()
{
    downloadtoboard(5, 2, 0, ui->spinBox_V_close_4_8->value());
}

void MainWindow::on_spinBox_V_start_close_0_4_editingFinished()
{
    downloadtoboard(5, 3, 0, ui->spinBox_V_close_0_4->value());
}

void MainWindow::on_spinBox_V_start_close_N4_0_editingFinished()
{
    downloadtoboard(5, 4, 0, ui->spinBox_V_close_N4_0->value());
}

void MainWindow::on_spinBox_V_start_close_N8_N4_editingFinished()
{
    downloadtoboard(5, 5, 0, ui->spinBox_V_close_N8_N4->value());
}

void MainWindow::on_spinBox_V_start_close_N10_N8_editingFinished()
{
    downloadtoboard(5, 6, 0, ui->spinBox_V_close_N10_N8->value());
}

void MainWindow::on_spinBox_V_start_close_N12_N10_editingFinished()
{
    downloadtoboard(5, 7, 0, ui->spinBox_V_close_N12_N10->value());
}

void MainWindow::on_spinBox_V_close_10_12_editingFinished()
{
    downloadtoboard(6, 0, 0, ui->spinBox_V_close_10_12->value());
}

void MainWindow::on_spinBox_V_close_8_10_editingFinished()
{
    downloadtoboard(6, 1, 0, ui->spinBox_V_close_8_10->value());
}

void MainWindow::on_spinBox_V_close_4_8_editingFinished()
{
    downloadtoboard(6, 2, 0, ui->spinBox_V_close_4_8->value());
}

void MainWindow::on_spinBox_V_close_0_4_editingFinished()
{
    downloadtoboard(6, 3, 0, ui->spinBox_V_close_0_4->value());
}

void MainWindow::on_spinBox_V_close_N4_0_editingFinished()
{
    downloadtoboard(6, 4, 0, ui->spinBox_V_close_N4_0->value());
}

void MainWindow::on_spinBox_V_close_N8_N4_editingFinished()
{
    downloadtoboard(6, 5, 0, ui->spinBox_V_close_N8_N4->value());
}

void MainWindow::on_spinBox_V_close_N10_N8_editingFinished()
{
    downloadtoboard(6, 6, 0, ui->spinBox_V_close_N10_N8->value());
}

void MainWindow::on_spinBox_V_close_N12_N10_editingFinished()
{
    downloadtoboard(6, 7, 0, ui->spinBox_V_close_N12_N10->value());
}

void MainWindow::on_spinBox_V_End_Close_10_12_editingFinished()
{
    downloadtoboard(7, 0, 0, ui->spinBox_V_End_Close_10_12->value());
}

void MainWindow::on_spinBox_V_End_close_8_10_editingFinished()
{
    downloadtoboard(7, 1, 0, ui->spinBox_V_End_close_8_10->value());
}

void MainWindow::on_spinBox_V_End_close_4_8_editingFinished()
{
    downloadtoboard(7, 2, 0, ui->spinBox_V_End_close_4_8->value());
}

void MainWindow::on_spinBox_V_End_close_0_4_editingFinished()
{
    downloadtoboard(7, 3, 0, ui->spinBox_V_End_close_0_4->value());
}

void MainWindow::on_spinBox_V_End_close_N4_0_editingFinished()
{
    downloadtoboard(7, 4, 0, ui->spinBox_V_End_close_N4_0->value());
}

void MainWindow::on_spinBox_V_End_close_N8_N4_editingFinished()
{
    downloadtoboard(7, 5, 0, ui->spinBox_V_End_close_N8_N4->value());
}

void MainWindow::on_spinBox_V_End_close_N10_N8_editingFinished()
{
    downloadtoboard(7, 6, 0, ui->spinBox_V_End_close_N10_N8->value());
}

void MainWindow::on_spinBox_V_End_close_N12_N10_editingFinished()
{
    downloadtoboard(7, 7, 0, ui->spinBox_V_End_close_N12_N10->value());
}




void MainWindow::on_cmd_Download_clicked()
{
    m_Page1_download_index=48;
}

void MainWindow::on_cmd_Download_2_clicked()
{
    m_Page2_download_index=48;
}

void MainWindow::on_cmd_Download_3_clicked()
{
    m_Page3_download_index=48;
}
void MainWindow::on_cmd_Download_4_clicked()
{
    m_Page4_download_index=48;
}

void MainWindow::on_cmd_Download_5_clicked()
{
    m_Page5_download_index=48;
}
void MainWindow::on_cmd_Download_6_clicked()
{
    m_Page6_download_index=48;
}

void MainWindow::on_cmd_Download_7_clicked()
{
    m_Page7_download_index=48;
}
void MainWindow::on_cmd_Download_8_clicked()
{
    m_Page8_download_index=48;
}


void MainWindow::on_cmd_Download_Pitch_Angle_Test_clicked()
{
    m_Page_Pitch_Test_download_index = 48;
}

void MainWindow::on_cmd_Download_Nose_Angle_Test_clicked()
{
    m_Page_Nose_Test_download_index = 48;
}


void MainWindow::on_Bnt_Next_Page_3_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_Bnt_Next_Page_6_clicked()
{
    ui->stackedWidget ->setCurrentIndex(1);
}

void MainWindow::on_Bnt_Next_Page_7_clicked()
{
    ui->stackedWidget ->setCurrentIndex(3);
}



void MainWindow::show_error_msg(QString error_int)
{
    uint32_t error_code = error_int.toUInt();
    if (error_code ==0)
        ui->cmd_error->setVisible(error_code != 0);

    ui->lbl_RELEASE_TO_ERROR->setVisible(error_code & 0x1);
    ui->lbl_DOOR_START_OPEN_TO_ERROR->setVisible(error_code & 0x2);
    ui->lbl_DOOR_OPEN_TO_ERROR->setVisible(error_code & 0x4);
    ui->lbl_DOOR_FULL_OPEN_TO_ERROR->setVisible(error_code & 0x8);
    ui->lbl_RAMP_STEW_TO_ERROR->setVisible(error_code & 0x1);

    ui->lbl_CLOSE_RELEASE_TO_ERROR->setVisible(error_code & 0x100);
    ui->lbl_CLOSE_DOOR_TO_ERROR->setVisible(error_code & 0x200);
    ui->lbl_DOOR_IS_NOT_MOVING->setVisible(error_code & 0x400);
}

void MainWindow::show_Door_Stat(QString door_stat)
{
    uint32_t index = door_stat.toUInt();
    if ((index<0) || (index >10))
        index = 10;

    QString strDoorstat[11]={"Manual","Power Opening","Power Closing","Manual Opening","Manual Closing","Door Full Opened","Door Full Closed","Reverse Opening","Reverse Closing","Door Failure","Signal N/A"};
    ui->lbl_Door_Status->setText(strDoorstat[index]);
    //   qDebug()<<"strDoorstat=" <<strDoorstat[index]<<";index ="<<index;
}
void MainWindow::on_cmd_return_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_error_clicked()
{
    ui->stackedWidget ->setCurrentIndex(4);
}

void MainWindow::on_cmd_BraunOP_clicked()
{
    QString msg = "#start" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_N12_N10_clicked()
{
    ui->stackedWidget ->setCurrentIndex(1);
}

void MainWindow::on_cmd_N10_N8_clicked()
{
    ui->stackedWidget ->setCurrentIndex(2);
}

void MainWindow::on_cmd_N8_N5_clicked()
{
    ui->stackedWidget ->setCurrentIndex(3);
}

void MainWindow::on_cmd_N5_0_clicked()
{
    ui->stackedWidget ->setCurrentIndex(4);
}

void MainWindow::on_cmd_0_5_clicked()
{
    ui->stackedWidget ->setCurrentIndex(5);
}

void MainWindow::on_cmd_5_8_clicked()
{
    ui->stackedWidget ->setCurrentIndex(6);
}

void MainWindow::on_cmd_8_10_clicked()
{
    ui->stackedWidget ->setCurrentIndex(7);
}

void MainWindow::on_cmd_10_12_clicked()
{
    ui->stackedWidget ->setCurrentIndex(8);
}
/*
 * Copy the log from the screen to the USB
*/
void MainWindow::on_cmd_Save_Log_clicked()
{
    SaveEven2File(false);
}

void MainWindow::on_cmd_return_2_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_3_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_4_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_5_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_6_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_7_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_8_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_9_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}


/*************************************************************************************
 * Recipe Save functions
 */
void MainWindow::on_cmd_Recipe_Save_clicked()
{
    writeINISetting(1);
}

void MainWindow::on_cmd_Recipe_Save_2_clicked()
{
    writeINISetting(2);
}

void MainWindow::on_cmd_Recipe_Save_3_clicked()
{
    writeINISetting(3);
}

void MainWindow::on_cmd_Recipe_Save_4_clicked()
{
    writeINISetting(4);
}

void MainWindow::on_cmd_Recipe_Save_5_clicked()
{
    writeINISetting(5);
}
void MainWindow::on_cmd_Recipe_Save_6_clicked()
{
    writeINISetting(6);
}

void MainWindow::on_cmd_Recipe_Save_7_clicked()
{
    writeINISetting(7);
}
void MainWindow::on_cmd_Recipe_Save_8_clicked()
{
    writeINISetting(8);
}
/////////////////////////////////////////////////////////////////////////////////////

void MainWindow::on_cmd_RecipeUpload_clicked()
{
    QString msg = "#b;1" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}


void MainWindow::on_cmd_RecipeUpload_2_clicked()
{
    QString msg = "#b;2" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_3_clicked()
{
    QString msg = "#b;3" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_4_clicked()
{
    QString msg = "#b;4" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_5_clicked()
{
    QString msg = "#b;5" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}


void MainWindow::on_cmd_RecipeUpload_6_clicked()
{
    QString msg = "#b;6" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_7_clicked()
{
    QString msg = "#b;7" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_8_clicked()
{
    QString msg = "#b;8" ;
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_9_clicked()
{

}

void MainWindow::on_cmd_Clear_Log_clicked()
{
    ui->txt_EventLog->clear();
}

void MainWindow::on_cmd_Run_clicked()
{
    QString msg;
    QString buttonText =ui->cmd_Run->text();
    if (buttonText =="Start")
    {
        msg = "#Run" ;
        ui->cmd_Run->setText("Stop");
        ui->cmd_Run->setStyleSheet("QPushButton{ background-color : green; color : white; }");
    }
    else
    {
        ui->cmd_Run->setText("Start");
        msg = "#Stop" ;
        ui->cmd_Run->setStyleSheet("QPushButton { background-color : yellow; color : red; }");
    }
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}
/*
void MainWindow::on_chk_Use_Virtual_Keyboard_stateChanged(int arg1)
{
    m_Use_Virtual_Keyboard = ui->chk_Use_Virtual_Keyboard->isChecked();
    QSettings setting("IGLS2LCD.ini","setting");
    setting.beginGroup("Normal_Setting:");
    setting.setValue("Use Virtual Keyboard",m_Use_Virtual_Keyboard );
    setting.endGroup();
    qDebug()<<"m_Use_Virtual_Keyboard=" <<m_Use_Virtual_Keyboard;
}
*/




void MainWindow::on_cmd_Nose_Angle_2_clicked()
{
 //  ui->stackedWidget ->setCurrentIndex(11);
}

void MainWindow::on_cmd_Nose_Angle_clicked()
{
      ui->stackedWidget ->setCurrentIndex(11);
}


void MainWindow::on_cmd_return_Pitch_Angle_Test_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_return_Nose_Angle_Test_clicked()
{
   ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_cmd_RecipeUpload_Pitch_Angle_Test_clicked()
{
    QString msg = "#AT;P" ;          //request pitch angle test
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_RecipeUpload_Nose_Angle_Test_clicked()
{
    QString msg = "#AT;N" ;       //request nose angle test.
    QByteArray str_send;//=str_value.toUtf8() ;
    str_send +=msg;
    str_send +=";\r";
    if(serial->isOpen()==true)
    {
        serial -> write(str_send);
        qDebug()<<str_send;
    }
}

void MainWindow::on_cmd_Pitch_Angle_clicked()
{
      ui->stackedWidget ->setCurrentIndex(10);
}

void MainWindow::on_cmd_Recipe_Save_Pitch_Angle_Test_clicked()
{
    writeINISetting(9);
}

void MainWindow::on_cmd_Recipe_Save_Nose_Angle_Test_clicked()
{
     writeINISetting(10);
}

void MainWindow::on_Bnt_LOG_Page_clicked()
{
    ui->stackedWidget ->setCurrentIndex(12);
}

void MainWindow::SaveEven2File(bool boardEvent)
{
    QString reportheader;
    bool USBFlashFound = false;
    QDateTime date = QDateTime::currentDateTime();
    QString exporttime = date.toString("yyyyMMdd-hhmmss");
    QMessageBox msgBox;
    QString location;
    QString PreName;
    if (boardEvent == true)
        PreName = "BoardEvent";
    else
        PreName = "DisplayEvent";

    qDebug()<<"Save button clicked" ;
    //if (ui->txt_EventLog->document()->isEmpty());
    //return;

    msgBox.setStyleSheet("width:500; font:30pt Arial;");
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
                    QString destPath = location+'/' + PreName + "-" + exporttime + ".csv";
                    qDebug()<< "destPath:"+destPath;

                    QFile csvFile (destPath);
                    if (!csvFile.open(QFile::WriteOnly | QFile::Text))
                    {
                        qDebug("failed to open csv file");
                        //        return;
                    }

                    //reportheader =sqlstring.mid(sqlstring.indexOf(" "),(sqlstring.indexOf("(")-sqlstring.indexOf(" ")));
                    //qDebug()<<reportheader;

                    QTextStream outStream(&csvFile);
                    outStream.setCodec("UTF-8");
 /*                 outStream << reportheader;
                    outStream <<'\n';
                    while (query->next())
                    {
                        const QSqlRecord record = query->record();
                        qDebug()<<query;
                        for (int i=0, recCount = record.count() ; i<recCount ; ++i){
                            if (i>0)
                                outStream << ',';
                            outStream << escapedCSV(record.value(i).toString());
                            // qDebug()<< "outstream "+record.value(i).toString();
                        }
                        outStream << '\n';
                    }
*/
                    QString text ;
                    if (boardEvent == true)
                    {
                        text = ui->txt_EventLog_From_Board->toPlainText();
                    }
                    else
                    {
                        text = ui->txt_EventLog->toPlainText();
                    }
                    //qDebug()<< "text=" << text;
                    outStream << text;
                    msgBox.setInformativeText("The log are saved to " + exporttime + ".csv");
                    msgBox.setStandardButtons(QMessageBox::Ok);
                    msgBox.exec();
                }  //end of if (location.contains("media/pi",Qt::CaseInsensitive))
            }
        }
        //ui->txt_EventLog->clear();
    }
    if (!USBFlashFound)
    {
        msgBox.setInformativeText("No USB drive is connected to port!");
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
    }
}

/**
 * @brief MainWindow::on_cmd_Save_Log_2_clicked
 * Save the board event to the file
 */
void MainWindow::on_cmd_Save_Log_2_clicked()
{
    SaveEven2File(true);
}

void MainWindow::on_cmd_return_10_clicked()
{
    ui->stackedWidget ->setCurrentIndex(0);
}

void MainWindow::on_stackedWidget_currentChanged(int arg1)
{
    ui->txt_EventLog->setStyleSheet("QTextEdit QScrollBar:vertical {width:40px;}");
    ui->txt_EventLog_From_Board->setStyleSheet("QTextEdit QScrollBar:vertical {width:40px;}");
    //setStyleSheet("QTextEdit color: rgb(252, 233, 79);");

}

void MainWindow::on_cmd_Clear_Log_2_clicked()
{
       ui->txt_EventLog_From_Board->clear(); 
}

