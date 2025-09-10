#ifndef GENERAL_H

#define GENERAL_H

#include <QString>
#include <QSettings>
#include <QMessageBox>
#include <QVariant>
#define SCREENWIDTH 800
#define MAXMSG 32
#define LCDMSGRECEIVED 1;
#define LCDMSGPROCESSED 2;

#define GRAPHMAXX 313
#define GRAPHMINX 113
#define GRAPHMAXY 185
#define GRAPHMINY 5

#define MAXPAGE 9
#define MAINTENANCEMAXPAGE 2
#define VERSTRING "Ver:1.01"
 //1.01 for Add a temperature display

#define FLOWMIN 1
#define FLOWMAX 2
#define PRESMIN 3
#define PRESMAX 4
#define PRESSET 5

#define SHOW 1
#define COPYINGREADY 2
#define HIDE 3

#define RESETPASSWORD 1
#define CLEARDATABASE 2
#define TOPAUTHORITH 3
#define WRONGFILE -1

#define VALVETYPE 0x24   //00100100 Normal open /normal close valve
#include <QDebug>


typedef struct
{
    QString flowreading;
    QString pressurereading;
    QString status;
    QString steps;
    float time;
} SIGSTYPE;

typedef struct
{
    QString SetupID;
    QString Result;
    QString Flow;
    QString Pressure;
    QString Comments;
    QString barcode;
} ResultStruct;

typedef struct
{
    char rcvbuffer[64];
    uint8_t statusflag;
}  stLCDMsg ;



typedef enum {			/* JPEG marker codes */
  YELLOW  = 0x0,
  GREEN  = 0x1,
  RED  = 0x2,
  BLUE =0x3
} TESTRESULTCOLOR;

typedef enum {
    TESTING = 0,
    TESTEND =1,
    RESULTRECORD =2
}  TESTENDSTATUS;

typedef enum {
    NO_CMD = 0,
    STARTTEST =1,
    STOPTEST = 2,
    TESTTYPE = 3
}enuLCDEvent;

/* USER CODE END Includes */
typedef struct
{
//    float flowreading;
//    float pressurereading;
    float time;
    float totaltime;
    float x1;
    float x2;
    float y1;
    float y2;
    float xsteptime[14];
    QString strStatus;
    QString strSteps;
    QString strTime;
    QString TT;
    QString strPress;
    int8_t ExtpresCount;
    QString strMainPresName;
    QString strMinPresName;
    QString strExtPress;
    int32_t extPressDispCount;
    int32_t IntPresDispCount;
    QString strPressUnit;
    QString strFlowUnit;
    TESTRESULTCOLOR resultcolor;
    QString strFlowReading;
    int ShowBntsStatus;
    QString strIGLSVersion;
    QString strIGLSSN;
    QString strIGLSU2Info;
    QString FlowRaw;
    QString FlowEng;
    QString PresRaw;
    QString PresEng;
    QString ExtPresRaw;
    QString ExtPresEng;
    QString TempRaw;
    QString TempEng;
    QString ValveStatus;
    QString strcurrentStepnumber;
    QString SetupID;
    float dblA4;
} DispValueStruc;

typedef struct
{
    float flowMax;
    float flowMin;
    QString strflowMax;
    QString strflowMin;
    float testtime;
    QString strPresMax;
    QString strPresMin;
    QString strPresSet;
    QString strSetupID;
    float FMinY;  //GRAPH display MIN
    float FMaxY;  //Graph display Max
    int totalsteps;
} SetupStruct;

typedef struct
{
    bool onlytime;      //only update step time, such as switch the testtype
    QString m_Steptime[15];
    bool valvestatus[15][8];
    QString m_StepName[15];
} ValveStruct;


typedef struct
{
    QString Braun_Op;
    QString Conv_Disable;
    QString Door_Ajar;
    QString Latched_Switch;
    QString Kneel_Disabled;
    QString Lock_Status;
    QString Outside_Handle;
    QString Full_Door_Open;
    QString Bump_Strip;
    QString Open_Motor_Cur;
    QString Close_Motor_Cur;
    QString Encode_Reading;  //GRAPH display MIN

    QString Step;
    QString AngleX;
    QString AngleY;
    QString AngleZ;
    QString NoseAngle;
    QString SideAngle;
    QString Door_speed;
    QString Motor_Start_Open;
    QString Motor_Opening;
    QString Motor_Near_Opened;
    QString Motor_Start_Close;
    QString Motor_Closing;
    QString Motor_Near_Closed;
    QString Motor_Unlatch;
    QString Unlatch_Time;
    QString Error_Code;
    QString Door_stat;
    QString Sensor_Temp;
} BraunIOStruct;



typedef struct
{
    QString Clutch;
    QString Latch;
    QString ReleaseEn;
    QString ReleaseTrig;
    QString Lock_Coil;
    QString LEDWhite;
    QString LEDYellow;
    QString LEDRed;
} BraunDOStruct;

typedef struct
{
    qint16 V_1;    //10 to 12 degree
    qint16 V_2;    //8 to 10 degree
    qint16 V_3;    //5 to 8 degree
    qint16 V_4;    //0 to 5 degree
    qint16 V_5;    //-5 to 0 degree
    qint16 V_6;    //-8 to -5 degree
    qint16 V_7;    //-10 to -8 degree
    qint16 V_8;    //-10 to -12 degree
} SpeedbyAngle;

typedef struct
{
    QString Park_stat;
    QString Kneel_stat;
    QString Ramp_stat;
} CAN_Status;

#endif // GENERAL_H
