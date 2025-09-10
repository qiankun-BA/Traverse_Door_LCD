#ifndef PROCESSDATA_H
#define PROCESSDATA_H

#include <QMainWindow>
#include <QObject>
#include "General.h"
//#include "mainwindow.h"
#include "inc/global.h"
class ProcessData : public QObject
{
    Q_OBJECT
public:
    explicit ProcessData(QObject *parent = nullptr);
    void ProcessSerialRxData(QString RxString);

public:
    QString CANMsg;
    QString DoorBoardVersion1,DoorBoardVersion2;
    QString StrDoorBoardEvent;

    BraunIOStruct braunIO;
    BraunDOStruct braunDO;
    BraunIOStruct Pre_braunIO;
    BraunDOStruct Pre_braunDO;
    CAN_Status CAN_status;
    CAN_Status pre_CAN_status;
    SpeedbyAngle V_Open_Start_N12_To_N10;      //Start Open speed in -12 to -10 degree
    SpeedbyAngle V_Opening_N12_To_N10;         //Opening speed in -12 to -10 degree
    SpeedbyAngle V_Open_End_N12_To_N10;        //End Open speed in -12 to -10 degree

    SpeedbyAngle V_Open_Start_N10_To_N8;     //Start Open speed in -10 to -8 degree
    SpeedbyAngle V_Opening_N10_To_N8;        //Opening speed in -10 to -8 degree
    SpeedbyAngle V_Open_End_N10_To_N8;      //End Open speed in -10 to -8 degree

    SpeedbyAngle V_Open_Start_N8_To_N5;     //Start Open speed in -8 to -5 degree
    SpeedbyAngle V_Opening_N8_To_N5;        //Opening speed in -8 to -5 degree
    SpeedbyAngle V_Open_End_N8_To_N5;      //End Open speed in -8 to -5 degree

    SpeedbyAngle V_Open_Start_N5_To_0;     //Start Open speed in -5 to 0 degree
    SpeedbyAngle V_Opening_N5_To_0;        //Opening speed in -5 to 0 degree
    SpeedbyAngle V_Open_End_N5_To_0;      //End Open speed in -5 to 0 degree

    SpeedbyAngle V_Open_Start_0_To_5;     //Start Open speed in 0 to 5 degree
    SpeedbyAngle V_Opening_0_To_5;        //Opening speed in 0 to 5 degree
    SpeedbyAngle V_Open_End_0_To_5;       //End Open speed in 0 to 5 degree

    SpeedbyAngle V_Open_Start_5_To_8;     //Start Open speed in 5 to 8 degree
    SpeedbyAngle V_Opening_5_To_8;        //Opening speed in 5 to 8 degree
    SpeedbyAngle V_Open_End_5_To_8;       //End Open speed in 5 to 8 degree

    SpeedbyAngle V_Open_Start_8_To_10;     //Start Open speed in 8 to 10 degree
    SpeedbyAngle V_Opening_8_To_10;        //Opening speed in 8 to 10 degree
    SpeedbyAngle V_Open_End_8_To_10;       //End Open speed in 8 to 10 degree

    SpeedbyAngle V_Open_Start_10_To_12;     //Start Open speed in 10 to 12 degree
    SpeedbyAngle V_Opening_10_To_12;        //Opening speed in 10 to 12 degree
    SpeedbyAngle V_Open_End_10_To_12;       //End Open speed in 10 to 12 degree

    SpeedbyAngle V_Close_Start_N12_To_N10;		//Start Close speed in -12 to -10 degree
    SpeedbyAngle V_Closing_N12_To_N10;           //Closeing speed in -12 to -10 degree
    SpeedbyAngle V_Close_End_N12_To_N10;         //End Close speed in -12 to -10 degree

    SpeedbyAngle V_Close_Start_N10_To_N8;      //Start Close speed in -10 to -8 degree
    SpeedbyAngle V_Closing_N10_To_N8;           //Closeing speed in -10 to -8 degree
    SpeedbyAngle V_Close_End_N10_To_N8;        //End Close speed in -10 to -8 degree

    SpeedbyAngle V_Close_Start_N8_To_N5;      //Start Close speed in -10 to -8 degree
    SpeedbyAngle V_Closing_N8_To_N5;           //Closeing speed in -10 to -8 degree
    SpeedbyAngle V_Close_End_N8_To_N5;        //End Close speed in -10 to -8 degree

    SpeedbyAngle V_Close_Start_N5_To_0;      //Start Close speed in -10 to -8 degree
    SpeedbyAngle V_Closing_N5_To_0;           //Closeing speed in -10 to -8 degree
    SpeedbyAngle V_Close_End_N5_To_0;        //End Close speed in -10 to -8 degree


    SpeedbyAngle V_Close_Start_0_To_5;      //Start Close speed in 5 to 10 degree
    SpeedbyAngle V_Closing_0_To_5;          //Closeing speed in 5 to 10 degree
    SpeedbyAngle V_Close_End_0_To_5;        //End Close speed in 5 to 10 degree

    SpeedbyAngle V_Close_Start_5_To_8;      //Start Close speed in 5 to 10 degree
    SpeedbyAngle V_Closing_5_To_8;          //Closeing speed in 5 to 10 degree
    SpeedbyAngle V_Close_End_5_To_8;        //End Close speed in 5 to 10 degree

    SpeedbyAngle V_Close_Start_8_To_10;      //Start Close speed in 5 to 10 degree
    SpeedbyAngle V_Closing_8_To_10;          //Closeing speed in 5 to 10 degree
    SpeedbyAngle V_Close_End_8_To_10;        //End Close speed in 5 to 10 degree

    SpeedbyAngle V_Close_Start_10_To_12;      //Start Close speed in 5 to 10 degree
    SpeedbyAngle V_Closing_10_To_12;          //Closeing speed in 5 to 10 degree
    SpeedbyAngle V_Close_End_10_To_12;        //End Close speed in 5 to 10 degree

    SpeedbyAngle V_Open_Start_Test_Pitch;         //Motor power for Pitch angle test_Open
    SpeedbyAngle V_Opening_Test_Pitch;
    SpeedbyAngle V_Open_End_Test_Pitch;

    SpeedbyAngle V_Close_Start_Test_Pitch;       //Motor power for Pitch angle test_Close
    SpeedbyAngle V_Closing_Test_Pitch;
    SpeedbyAngle V_Close_End_Test_Pitch;

    SpeedbyAngle V_Open_Start_Test_Nose;         //Motor power for Nose angle test_Open
    SpeedbyAngle V_Opening_Test_Nose;
    SpeedbyAngle V_Open_End_Test_Nose;

    SpeedbyAngle V_Close_Start_Test_Nose;       //Motor power for Nose angle test_Close
    SpeedbyAngle V_Closing_Test_Nose;
    SpeedbyAngle V_Close_End_Test_Nose;

    DispValueStruc STDisValue,PreSTDisValue;
    SetupStruct NewSTsetup,PreSTsetup;
    ValveStruct m_ValveSetup;

    bool m_UpdateSetupRequest;
    TESTENDSTATUS m_TestEndStatus;
    int Time_Pull_Door_Latch_Nose[8];
    int Time_Pull_Door_Latch_Pitch[8];
private:
 //   QMainWindow m_mainwindows;
   bool checkStrtoNumber(QString);
signals:
    void bntStatusRequest(int bntstatus);
    void sig_startScreenSaver(bool bstart);
//    void updateStepSetupTable(ValveStruct,int);
    void updateSensorReading(DispValueStruc,SetupStruct);
    void updateRealTimeValveStatus(DispValueStruc);
    void UpdateSetting_Page1();
    void UpdateSetting_Page2();
    void UpdateSetting_Page3();
    void UpdateSetting_Page4();
    void UpdateSetting_Page5();
    void UpdateSetting_Page6();
    void UpdateSetting_Page7();
    void UpdateSetting_Page8();

    void UpdateSetting_Page_Test_Pitch();
    void UpdateSetting_Page_Test_Nose();

public slots:
    void TimerEvent();
};

#endif // PROCESSDATA_H
