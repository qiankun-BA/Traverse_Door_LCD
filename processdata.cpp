#include "processdata.h"
#include <QDebug>

uint8_t isdigit(char *text)
{
    int j;
    j = strlen(text);
    while(j--)
    {
        if(text[j] >= '0' && text[j] <= '9')
            continue;

        return 0;
    }
    return 1;
}

uint8_t CheckFloatStr(char* str)
{
    int len,result;
    float ignore;
    //strcpy (debugstr, strSplited[0]);
    //								printf(" %s  \r\n",str);
    if (strlen(str)<1)
        return 0;

    //   char *str1 = "5.23";
    //	strcpy(str,str1);
    int ret = sscanf(str, "%f %n", &ignore, &len);
    result= (ret==1 && !str[len]);
    return result;
}


ProcessData::ProcessData(QObject *parent) : QObject(parent)
{
    //   QObject::connect(this,SIGNAL(bntStatusRequest()),&m_mainwindows,SLOT(updatebuttonStatus));
    STDisValue.ExtpresCount = false;
    STDisValue.strIGLSVersion = "20300";
}


QString strSplited[10];
int rxlistcount;
QString strLastRxlist;
void ProcessData::ProcessSerialRxData(QString RxString)
{
    int j=0;
      int steps;
      int valveconf;
      QStringList strlist;
      bool ok;
      //    RxStr ="t \" 1.100 \" 4 24";
      int index=0;
      //    qDebug() << "recieved: "+RxString +"\n";
      QStringList RxStrList1 = RxString.split("\r");
      QStringList RxStrList = RxStrList1[0].split(";");
    //  RxStrList[0] = strLastRxlist + RxStrList[0];
      rxlistcount = RxStrList.count();
      strLastRxlist = RxStrList[rxlistcount-1];
      if (RxStrList[0] == QString("CAN"))
      {
          CANMsg = RxStrList[1]+";"+RxStrList[2]+";"+RxStrList[3]+";" + RxStrList[4]+";" + RxStrList[5]+";" +RxStrList[6]+";" +RxStrList[7]+";"+RxStrList[8]+";";
          //qDebug() << "CANMsg: "+CANMsg +"\n";
      }
      if (RxStrList[0] == QString("IOStatus-1"))
      {
    //qDebug() << "strLastRxlist: "+strLastRxlist +"\n";
          //   QChar asciival[64];
          //   for (auto rxstr: RxStrList)
          if (rxlistcount>=13)
          {
              for (j=0;j<rxlistcount;j++)
              {
                    braunIO.Braun_Op = RxStrList[1];
                    braunIO.Conv_Disable = RxStrList[2];
                    braunIO.Door_Ajar = RxStrList[3];
                    braunIO.Latched_Switch = RxStrList[4];
                    braunIO.Kneel_Disabled = RxStrList[5];
                    braunIO.Lock_Status = RxStrList[6];
                    braunIO.Outside_Handle=RxStrList[7];
                    braunIO.Full_Door_Open=RxStrList[8];
                    braunIO.Open_Motor_Cur=RxStrList[9];
                    braunIO.Close_Motor_Cur=RxStrList[10];
                    braunIO.Encode_Reading=RxStrList[12];
                    braunIO.Step = RxStrList[13];

 /*                  braunIO.AngleX = RxStrList[14];
                    braunIO.AngleY = RxStrList[15];
                    braunIO.AngleZ = RxStrList[16];
                    braunIO.NoseAngle = RxStrList[17];
                    braunIO.SideAngle = RxStrList[18];
                    braunIO.Door_speed = RxStrList[19];
                    braunIO.Motor_Start_Open = RxStrList[20];
                    braunIO.Motor_Opening = RxStrList[21];
                    braunIO.Motor_Near_Opened = RxStrList[22];
                    braunIO.Motor_Start_Close = RxStrList[23];
                    braunIO.Motor_Closing = RxStrList[24];
                    braunIO.Motor_Near_Closed = RxStrList[25];
                    braunIO.Error_Code = RxStrList[26];
                    braunIO.Door_stat = RxStrList[27];
 */             }
          }
      }
          if (RxStrList[0] == QString("IOStatus-2"))
          {
              if (rxlistcount>=17)
              {
                  for (j=0;j<rxlistcount;j++)
                  {
                       braunIO.AngleX = RxStrList[1];
                        braunIO.AngleY = RxStrList[2];
                        braunIO.AngleZ = RxStrList[3];
                        braunIO.NoseAngle = RxStrList[4];
                        braunIO.SideAngle = RxStrList[5];
                        braunIO.Door_speed = RxStrList[6];
                        braunIO.Motor_Start_Open = RxStrList[7];
                        braunIO.Motor_Opening = RxStrList[8];
                        braunIO.Motor_Near_Opened = RxStrList[9];
                        braunIO.Motor_Start_Close = RxStrList[10];
                        braunIO.Motor_Closing = RxStrList[11];
                        braunIO.Motor_Near_Closed = RxStrList[12];
                        braunIO.Error_Code = RxStrList[13];
                        braunIO.Door_stat = RxStrList[14];
                        braunIO.Sensor_Temp = RxStrList[15];
                        braunIO.Motor_Unlatch = RxStrList[16];
                        braunIO.Unlatch_Time = RxStrList[17];
                  }
              }
      }

      if (RxStrList[0] == QString("Output"))
      {
    //qDebug() << "strLastRxlist: "+strLastRxlist +"\n";
          //   QChar asciival[64];
          //   for (auto rxstr: RxStrList)
          if (rxlistcount>=14)
          {
              for (j=0;j<rxlistcount;j++)
              {
                    braunDO.Clutch = RxStrList[1];
                    braunDO.Latch = RxStrList[2];
                    braunDO.ReleaseEn = RxStrList[3];
                    braunDO.LEDWhite = RxStrList[4];
                    braunDO.LEDYellow = RxStrList[5];
                    braunDO.LEDRed=RxStrList[6];
                    CAN_status.Park_stat =RxStrList[7];
                    CAN_status.Kneel_stat =RxStrList[8];
                    CAN_status.Ramp_stat =RxStrList[9];
                    braunDO.ReleaseTrig = RxStrList[10];
                    braunDO.Lock_Coil=RxStrList[11];
                    DoorBoardVersion1 = RxStrList[12];
                    DoorBoardVersion2 = RxStrList[13];
              }
          }
      }

      if (RxStrList[0] == QString("Log"))
      {
            StrDoorBoardEvent = RxStrList[1];
      }

      if (RxStrList[0] == QString("OpenV1"))
      {
          V_Open_Start_N12_To_N10.V_1 =RxStrList[1].toInt();
          V_Open_Start_N12_To_N10.V_2 =RxStrList[2].toInt();
          V_Open_Start_N12_To_N10.V_3 =RxStrList[3].toInt();
          V_Open_Start_N12_To_N10.V_4 =RxStrList[4].toInt();
          V_Open_Start_N12_To_N10.V_5 =RxStrList[5].toInt();
          V_Open_Start_N12_To_N10.V_6 =RxStrList[6].toInt();
          V_Open_Start_N12_To_N10.V_7 =RxStrList[7].toInt();
          V_Open_Start_N12_To_N10.V_8 =RxStrList[8].toInt();

          V_Opening_N12_To_N10.V_1 =RxStrList[9].toInt();
          V_Opening_N12_To_N10.V_2 =RxStrList[10].toInt();
          V_Opening_N12_To_N10.V_3 =RxStrList[11].toInt();
          V_Opening_N12_To_N10.V_4 =RxStrList[12].toInt();
          V_Opening_N12_To_N10.V_5 =RxStrList[13].toInt();
          V_Opening_N12_To_N10.V_6 =RxStrList[14].toInt();
          V_Opening_N12_To_N10.V_7 =RxStrList[15].toInt();
          V_Opening_N12_To_N10.V_8 =RxStrList[16].toInt();

          V_Open_End_N12_To_N10.V_1 =RxStrList[17].toInt();
          V_Open_End_N12_To_N10.V_2 =RxStrList[18].toInt();
          V_Open_End_N12_To_N10.V_3 =RxStrList[19].toInt();
          V_Open_End_N12_To_N10.V_4 =RxStrList[20].toInt();
          V_Open_End_N12_To_N10.V_5 =RxStrList[21].toInt();
          V_Open_End_N12_To_N10.V_6 =RxStrList[22].toInt();
          V_Open_End_N12_To_N10.V_7 =RxStrList[23].toInt();
          V_Open_End_N12_To_N10.V_8 =RxStrList[24].toInt();

          emit UpdateSetting_Page1();
      }

      if (RxStrList[0] == QString("CloseV1"))
      {
          V_Close_Start_N12_To_N10.V_1 =RxStrList[1].toInt();
          V_Close_Start_N12_To_N10.V_2 =RxStrList[2].toInt();
          V_Close_Start_N12_To_N10.V_3 =RxStrList[3].toInt();
          V_Close_Start_N12_To_N10.V_4 =RxStrList[4].toInt();
          V_Close_Start_N12_To_N10.V_5 =RxStrList[5].toInt();
          V_Close_Start_N12_To_N10.V_6 =RxStrList[6].toInt();
          V_Close_Start_N12_To_N10.V_7 =RxStrList[7].toInt();
          V_Close_Start_N12_To_N10.V_8 =RxStrList[8].toInt();

          V_Closing_N12_To_N10.V_1 =RxStrList[9].toInt();
          V_Closing_N12_To_N10.V_2 =RxStrList[10].toInt();
          V_Closing_N12_To_N10.V_3 =RxStrList[11].toInt();
          V_Closing_N12_To_N10.V_4 =RxStrList[12].toInt();
          V_Closing_N12_To_N10.V_5 =RxStrList[13].toInt();
          V_Closing_N12_To_N10.V_6 =RxStrList[14].toInt();
          V_Closing_N12_To_N10.V_7 =RxStrList[15].toInt();
          V_Closing_N12_To_N10.V_8 =RxStrList[16].toInt();

          V_Close_End_N12_To_N10.V_1 =RxStrList[17].toInt();
          V_Close_End_N12_To_N10.V_2 =RxStrList[18].toInt();
          V_Close_End_N12_To_N10.V_3 =RxStrList[19].toInt();
          V_Close_End_N12_To_N10.V_4 =RxStrList[20].toInt();
          V_Close_End_N12_To_N10.V_5 =RxStrList[21].toInt();
          V_Close_End_N12_To_N10.V_6 =RxStrList[22].toInt();
          V_Close_End_N12_To_N10.V_7 =RxStrList[23].toInt();
          V_Close_End_N12_To_N10.V_8 =RxStrList[24].toInt();
          emit UpdateSetting_Page1();
      }


      if (RxStrList[0] == QString("OpenV2"))
       {
           V_Open_Start_N10_To_N8.V_1 =RxStrList[1].toInt();
           V_Open_Start_N10_To_N8.V_2 =RxStrList[2].toInt();
           V_Open_Start_N10_To_N8.V_3 =RxStrList[3].toInt();
           V_Open_Start_N10_To_N8.V_4 =RxStrList[4].toInt();
           V_Open_Start_N10_To_N8.V_5 =RxStrList[5].toInt();
           V_Open_Start_N10_To_N8.V_6 =RxStrList[6].toInt();
           V_Open_Start_N10_To_N8.V_7 =RxStrList[7].toInt();
           V_Open_Start_N10_To_N8.V_8 =RxStrList[8].toInt();

           V_Opening_N10_To_N8.V_1 =RxStrList[9].toInt();
           V_Opening_N10_To_N8.V_2 =RxStrList[10].toInt();
           V_Opening_N10_To_N8.V_3 =RxStrList[11].toInt();
           V_Opening_N10_To_N8.V_4 =RxStrList[12].toInt();
           V_Opening_N10_To_N8.V_5 =RxStrList[13].toInt();
           V_Opening_N10_To_N8.V_6 =RxStrList[14].toInt();
           V_Opening_N10_To_N8.V_7 =RxStrList[15].toInt();
           V_Opening_N10_To_N8.V_8 =RxStrList[16].toInt();

           V_Open_End_N10_To_N8.V_1 =RxStrList[17].toInt();
           V_Open_End_N10_To_N8.V_2 =RxStrList[18].toInt();
           V_Open_End_N10_To_N8.V_3 =RxStrList[19].toInt();
           V_Open_End_N10_To_N8.V_4 =RxStrList[20].toInt();
           V_Open_End_N10_To_N8.V_5 =RxStrList[21].toInt();
           V_Open_End_N10_To_N8.V_6 =RxStrList[22].toInt();
           V_Open_End_N10_To_N8.V_7 =RxStrList[23].toInt();
           V_Open_End_N10_To_N8.V_8 =RxStrList[24].toInt();
           emit UpdateSetting_Page2();
       }

       if (RxStrList[0] == QString("CloseV2"))
       {
           V_Close_Start_N10_To_N8.V_1 =RxStrList[1].toInt();
           V_Close_Start_N10_To_N8.V_2 =RxStrList[2].toInt();
           V_Close_Start_N10_To_N8.V_3 =RxStrList[3].toInt();
           V_Close_Start_N10_To_N8.V_4 =RxStrList[4].toInt();
           V_Close_Start_N10_To_N8.V_5 =RxStrList[5].toInt();
           V_Close_Start_N10_To_N8.V_6 =RxStrList[6].toInt();
           V_Close_Start_N10_To_N8.V_7 =RxStrList[7].toInt();
           V_Close_Start_N10_To_N8.V_8 =RxStrList[8].toInt();

           V_Closing_N10_To_N8.V_1 =RxStrList[9].toInt();
           V_Closing_N10_To_N8.V_2 =RxStrList[10].toInt();
           V_Closing_N10_To_N8.V_3 =RxStrList[11].toInt();
           V_Closing_N10_To_N8.V_4 =RxStrList[12].toInt();
           V_Closing_N10_To_N8.V_5 =RxStrList[13].toInt();
           V_Closing_N10_To_N8.V_6 =RxStrList[14].toInt();
           V_Closing_N10_To_N8.V_7 =RxStrList[15].toInt();
           V_Closing_N10_To_N8.V_8 =RxStrList[16].toInt();

           V_Close_End_N10_To_N8.V_1 =RxStrList[17].toInt();
           V_Close_End_N10_To_N8.V_2 =RxStrList[18].toInt();
           V_Close_End_N10_To_N8.V_3 =RxStrList[19].toInt();
           V_Close_End_N10_To_N8.V_4 =RxStrList[20].toInt();
           V_Close_End_N10_To_N8.V_5 =RxStrList[21].toInt();
           V_Close_End_N10_To_N8.V_6 =RxStrList[22].toInt();
           V_Close_End_N10_To_N8.V_7 =RxStrList[23].toInt();
           V_Close_End_N10_To_N8.V_8 =RxStrList[24].toInt();
           emit UpdateSetting_Page2();
       }
//qDebug() << "braunIO.Step ="+braunIO.Step  +"\n";


       if (RxStrList[0] == QString("OpenV3"))
        {
            V_Open_Start_N8_To_N5.V_1 =RxStrList[1].toInt();
            V_Open_Start_N8_To_N5.V_2 =RxStrList[2].toInt();
            V_Open_Start_N8_To_N5.V_3 =RxStrList[3].toInt();
            V_Open_Start_N8_To_N5.V_4 =RxStrList[4].toInt();
            V_Open_Start_N8_To_N5.V_5 =RxStrList[5].toInt();
            V_Open_Start_N8_To_N5.V_6 =RxStrList[6].toInt();
            V_Open_Start_N8_To_N5.V_7 =RxStrList[7].toInt();
            V_Open_Start_N8_To_N5.V_8 =RxStrList[8].toInt();

            V_Opening_N8_To_N5.V_1 =RxStrList[9].toInt();
            V_Opening_N8_To_N5.V_2 =RxStrList[10].toInt();
            V_Opening_N8_To_N5.V_3 =RxStrList[11].toInt();
            V_Opening_N8_To_N5.V_4 =RxStrList[12].toInt();
            V_Opening_N8_To_N5.V_5 =RxStrList[13].toInt();
            V_Opening_N8_To_N5.V_6 =RxStrList[14].toInt();
            V_Opening_N8_To_N5.V_7 =RxStrList[15].toInt();
            V_Opening_N8_To_N5.V_8 =RxStrList[16].toInt();

            V_Open_End_N8_To_N5.V_1 =RxStrList[17].toInt();
            V_Open_End_N8_To_N5.V_2 =RxStrList[18].toInt();
            V_Open_End_N8_To_N5.V_3 =RxStrList[19].toInt();
            V_Open_End_N8_To_N5.V_4 =RxStrList[20].toInt();
            V_Open_End_N8_To_N5.V_5 =RxStrList[21].toInt();
            V_Open_End_N8_To_N5.V_6 =RxStrList[22].toInt();
            V_Open_End_N8_To_N5.V_7 =RxStrList[23].toInt();
            V_Open_End_N8_To_N5.V_8 =RxStrList[24].toInt();
            emit UpdateSetting_Page3();
        }

        if (RxStrList[0] == QString("CloseV3"))
        {
            V_Close_Start_N8_To_N5.V_1 =RxStrList[1].toInt();
            V_Close_Start_N8_To_N5.V_2 =RxStrList[2].toInt();
            V_Close_Start_N8_To_N5.V_3 =RxStrList[3].toInt();
            V_Close_Start_N8_To_N5.V_4 =RxStrList[4].toInt();
            V_Close_Start_N8_To_N5.V_5 =RxStrList[5].toInt();
            V_Close_Start_N8_To_N5.V_6 =RxStrList[6].toInt();
            V_Close_Start_N8_To_N5.V_7 =RxStrList[7].toInt();
            V_Close_Start_N8_To_N5.V_8 =RxStrList[8].toInt();

            V_Closing_N8_To_N5.V_1 =RxStrList[9].toInt();
            V_Closing_N8_To_N5.V_2 =RxStrList[10].toInt();
            V_Closing_N8_To_N5.V_3 =RxStrList[11].toInt();
            V_Closing_N8_To_N5.V_4 =RxStrList[12].toInt();
            V_Closing_N8_To_N5.V_5 =RxStrList[13].toInt();
            V_Closing_N8_To_N5.V_6 =RxStrList[14].toInt();
            V_Closing_N8_To_N5.V_7 =RxStrList[15].toInt();
            V_Closing_N8_To_N5.V_8 =RxStrList[16].toInt();

            V_Close_End_N8_To_N5.V_1 =RxStrList[17].toInt();
            V_Close_End_N8_To_N5.V_2 =RxStrList[18].toInt();
            V_Close_End_N8_To_N5.V_3 =RxStrList[19].toInt();
            V_Close_End_N8_To_N5.V_4 =RxStrList[20].toInt();
            V_Close_End_N8_To_N5.V_5 =RxStrList[21].toInt();
            V_Close_End_N8_To_N5.V_6 =RxStrList[22].toInt();
            V_Close_End_N8_To_N5.V_7 =RxStrList[23].toInt();
            V_Close_End_N8_To_N5.V_8 =RxStrList[24].toInt();
            emit UpdateSetting_Page3();
        }


        if (RxStrList[0] == QString("OpenV4"))
         {
             V_Open_Start_N5_To_0.V_1 =RxStrList[1].toInt();
             V_Open_Start_N5_To_0.V_2 =RxStrList[2].toInt();
             V_Open_Start_N5_To_0.V_3 =RxStrList[3].toInt();
             V_Open_Start_N5_To_0.V_4 =RxStrList[4].toInt();
             V_Open_Start_N5_To_0.V_5 =RxStrList[5].toInt();
             V_Open_Start_N5_To_0.V_6 =RxStrList[6].toInt();
             V_Open_Start_N5_To_0.V_7 =RxStrList[7].toInt();
             V_Open_Start_N5_To_0.V_8 =RxStrList[8].toInt();

             V_Opening_N5_To_0.V_1 =RxStrList[9].toInt();
             V_Opening_N5_To_0.V_2 =RxStrList[10].toInt();
             V_Opening_N5_To_0.V_3 =RxStrList[11].toInt();
             V_Opening_N5_To_0.V_4 =RxStrList[12].toInt();
             V_Opening_N5_To_0.V_5 =RxStrList[13].toInt();
             V_Opening_N5_To_0.V_6 =RxStrList[14].toInt();
             V_Opening_N5_To_0.V_7 =RxStrList[15].toInt();
             V_Opening_N5_To_0.V_8 =RxStrList[16].toInt();

             V_Open_End_N5_To_0.V_1 =RxStrList[17].toInt();
             V_Open_End_N5_To_0.V_2 =RxStrList[18].toInt();
             V_Open_End_N5_To_0.V_3 =RxStrList[19].toInt();
             V_Open_End_N5_To_0.V_4 =RxStrList[20].toInt();
             V_Open_End_N5_To_0.V_5 =RxStrList[21].toInt();
             V_Open_End_N5_To_0.V_6 =RxStrList[22].toInt();
             V_Open_End_N5_To_0.V_7 =RxStrList[23].toInt();
             V_Open_End_N5_To_0.V_8 =RxStrList[24].toInt();
             emit UpdateSetting_Page4();
         }

         if (RxStrList[0] == QString("CloseV4"))
         {
             V_Close_Start_N5_To_0.V_1 =RxStrList[1].toInt();
             V_Close_Start_N5_To_0.V_2 =RxStrList[2].toInt();
             V_Close_Start_N5_To_0.V_3 =RxStrList[3].toInt();
             V_Close_Start_N5_To_0.V_4 =RxStrList[4].toInt();
             V_Close_Start_N5_To_0.V_5 =RxStrList[5].toInt();
             V_Close_Start_N5_To_0.V_6 =RxStrList[6].toInt();
             V_Close_Start_N5_To_0.V_7 =RxStrList[7].toInt();
             V_Close_Start_N5_To_0.V_8 =RxStrList[8].toInt();

             V_Closing_N5_To_0.V_1 =RxStrList[9].toInt();
             V_Closing_N5_To_0.V_2 =RxStrList[10].toInt();
             V_Closing_N5_To_0.V_3 =RxStrList[11].toInt();
             V_Closing_N5_To_0.V_4 =RxStrList[12].toInt();
             V_Closing_N5_To_0.V_5 =RxStrList[13].toInt();
             V_Closing_N5_To_0.V_6 =RxStrList[14].toInt();
             V_Closing_N5_To_0.V_7 =RxStrList[15].toInt();
             V_Closing_N5_To_0.V_8 =RxStrList[16].toInt();

             V_Close_End_N5_To_0.V_1 =RxStrList[17].toInt();
             V_Close_End_N5_To_0.V_2 =RxStrList[18].toInt();
             V_Close_End_N5_To_0.V_3 =RxStrList[19].toInt();
             V_Close_End_N5_To_0.V_4 =RxStrList[20].toInt();
             V_Close_End_N5_To_0.V_5 =RxStrList[21].toInt();
             V_Close_End_N5_To_0.V_6 =RxStrList[22].toInt();
             V_Close_End_N5_To_0.V_7 =RxStrList[23].toInt();
             V_Close_End_N5_To_0.V_8 =RxStrList[24].toInt();
             emit UpdateSetting_Page4();
         }

         if (RxStrList[0] == QString("OpenV5"))
          {
              V_Open_Start_0_To_5.V_1 =RxStrList[1].toInt();
              V_Open_Start_0_To_5.V_2 =RxStrList[2].toInt();
              V_Open_Start_0_To_5.V_3 =RxStrList[3].toInt();
              V_Open_Start_0_To_5.V_4 =RxStrList[4].toInt();
              V_Open_Start_0_To_5.V_5 =RxStrList[5].toInt();
              V_Open_Start_0_To_5.V_6 =RxStrList[6].toInt();
              V_Open_Start_0_To_5.V_7 =RxStrList[7].toInt();
              V_Open_Start_0_To_5.V_8 =RxStrList[8].toInt();

              V_Opening_0_To_5.V_1 =RxStrList[9].toInt();
              V_Opening_0_To_5.V_2 =RxStrList[10].toInt();
              V_Opening_0_To_5.V_3 =RxStrList[11].toInt();
              V_Opening_0_To_5.V_4 =RxStrList[12].toInt();
              V_Opening_0_To_5.V_5 =RxStrList[13].toInt();
              V_Opening_0_To_5.V_6 =RxStrList[14].toInt();
              V_Opening_0_To_5.V_7 =RxStrList[15].toInt();
              V_Opening_0_To_5.V_8 =RxStrList[16].toInt();

              V_Open_End_0_To_5.V_1 =RxStrList[17].toInt();
              V_Open_End_0_To_5.V_2 =RxStrList[18].toInt();
              V_Open_End_0_To_5.V_3 =RxStrList[19].toInt();
              V_Open_End_0_To_5.V_4 =RxStrList[20].toInt();
              V_Open_End_0_To_5.V_5 =RxStrList[21].toInt();
              V_Open_End_0_To_5.V_6 =RxStrList[22].toInt();
              V_Open_End_0_To_5.V_7 =RxStrList[23].toInt();
              V_Open_End_0_To_5.V_8 =RxStrList[24].toInt();
              emit UpdateSetting_Page5();
          }

          if (RxStrList[0] == QString("CloseV5"))
          {
              V_Close_Start_0_To_5.V_1 =RxStrList[1].toInt();
              V_Close_Start_0_To_5.V_2 =RxStrList[2].toInt();
              V_Close_Start_0_To_5.V_3 =RxStrList[3].toInt();
              V_Close_Start_0_To_5.V_4 =RxStrList[4].toInt();
              V_Close_Start_0_To_5.V_5 =RxStrList[5].toInt();
              V_Close_Start_0_To_5.V_6 =RxStrList[6].toInt();
              V_Close_Start_0_To_5.V_7 =RxStrList[7].toInt();
              V_Close_Start_0_To_5.V_8 =RxStrList[8].toInt();

              V_Closing_0_To_5.V_1 =RxStrList[9].toInt();
              V_Closing_0_To_5.V_2 =RxStrList[10].toInt();
              V_Closing_0_To_5.V_3 =RxStrList[11].toInt();
              V_Closing_0_To_5.V_4 =RxStrList[12].toInt();
              V_Closing_0_To_5.V_5 =RxStrList[13].toInt();
              V_Closing_0_To_5.V_6 =RxStrList[14].toInt();
              V_Closing_0_To_5.V_7 =RxStrList[15].toInt();
              V_Closing_0_To_5.V_8 =RxStrList[16].toInt();

              V_Close_End_0_To_5.V_1 =RxStrList[17].toInt();
              V_Close_End_0_To_5.V_2 =RxStrList[18].toInt();
              V_Close_End_0_To_5.V_3 =RxStrList[19].toInt();
              V_Close_End_0_To_5.V_4 =RxStrList[20].toInt();
              V_Close_End_0_To_5.V_5 =RxStrList[21].toInt();
              V_Close_End_0_To_5.V_6 =RxStrList[22].toInt();
              V_Close_End_0_To_5.V_7 =RxStrList[23].toInt();
              V_Close_End_0_To_5.V_8 =RxStrList[24].toInt();
              emit UpdateSetting_Page5();
          }

          if (RxStrList[0] == QString("OpenV6"))
           {
               V_Open_Start_5_To_8.V_1 =RxStrList[1].toInt();
               V_Open_Start_5_To_8.V_2 =RxStrList[2].toInt();
               V_Open_Start_5_To_8.V_3 =RxStrList[3].toInt();
               V_Open_Start_5_To_8.V_4 =RxStrList[4].toInt();
               V_Open_Start_5_To_8.V_5 =RxStrList[5].toInt();
               V_Open_Start_5_To_8.V_6 =RxStrList[6].toInt();
               V_Open_Start_5_To_8.V_7 =RxStrList[7].toInt();
               V_Open_Start_5_To_8.V_8 =RxStrList[8].toInt();

               V_Opening_5_To_8.V_1 =RxStrList[9].toInt();
               V_Opening_5_To_8.V_2 =RxStrList[10].toInt();
               V_Opening_5_To_8.V_3 =RxStrList[11].toInt();
               V_Opening_5_To_8.V_4 =RxStrList[12].toInt();
               V_Opening_5_To_8.V_5 =RxStrList[13].toInt();
               V_Opening_5_To_8.V_6 =RxStrList[14].toInt();
               V_Opening_5_To_8.V_7 =RxStrList[15].toInt();
               V_Opening_5_To_8.V_8 =RxStrList[16].toInt();

               V_Open_End_5_To_8.V_1 =RxStrList[17].toInt();
               V_Open_End_5_To_8.V_2 =RxStrList[18].toInt();
               V_Open_End_5_To_8.V_3 =RxStrList[19].toInt();
               V_Open_End_5_To_8.V_4 =RxStrList[20].toInt();
               V_Open_End_5_To_8.V_5 =RxStrList[21].toInt();
               V_Open_End_5_To_8.V_6 =RxStrList[22].toInt();
               V_Open_End_5_To_8.V_7 =RxStrList[23].toInt();
               V_Open_End_5_To_8.V_8 =RxStrList[24].toInt();
               emit UpdateSetting_Page6();
           }

           if (RxStrList[0] == QString("CloseV6"))
           {
               V_Close_Start_5_To_8.V_1 =RxStrList[1].toInt();
               V_Close_Start_5_To_8.V_2 =RxStrList[2].toInt();
               V_Close_Start_5_To_8.V_3 =RxStrList[3].toInt();
               V_Close_Start_5_To_8.V_4 =RxStrList[4].toInt();
               V_Close_Start_5_To_8.V_5 =RxStrList[5].toInt();
               V_Close_Start_5_To_8.V_6 =RxStrList[6].toInt();
               V_Close_Start_5_To_8.V_7 =RxStrList[7].toInt();
               V_Close_Start_5_To_8.V_8 =RxStrList[8].toInt();

               V_Closing_5_To_8.V_1 =RxStrList[9].toInt();
               V_Closing_5_To_8.V_2 =RxStrList[10].toInt();
               V_Closing_5_To_8.V_3 =RxStrList[11].toInt();
               V_Closing_5_To_8.V_4 =RxStrList[12].toInt();
               V_Closing_5_To_8.V_5 =RxStrList[13].toInt();
               V_Closing_5_To_8.V_6 =RxStrList[14].toInt();
               V_Closing_5_To_8.V_7 =RxStrList[15].toInt();
               V_Closing_5_To_8.V_8 =RxStrList[16].toInt();

               V_Close_End_5_To_8.V_1 =RxStrList[17].toInt();
               V_Close_End_5_To_8.V_2 =RxStrList[18].toInt();
               V_Close_End_5_To_8.V_3 =RxStrList[19].toInt();
               V_Close_End_5_To_8.V_4 =RxStrList[20].toInt();
               V_Close_End_5_To_8.V_5 =RxStrList[21].toInt();
               V_Close_End_5_To_8.V_6 =RxStrList[22].toInt();
               V_Close_End_5_To_8.V_7 =RxStrList[23].toInt();
               V_Close_End_5_To_8.V_8 =RxStrList[24].toInt();
               emit UpdateSetting_Page6();
           }


           if (RxStrList[0] == QString("OpenV7"))
            {
                V_Open_Start_8_To_10.V_1 =RxStrList[1].toInt();
                V_Open_Start_8_To_10.V_2 =RxStrList[2].toInt();
                V_Open_Start_8_To_10.V_3 =RxStrList[3].toInt();
                V_Open_Start_8_To_10.V_4 =RxStrList[4].toInt();
                V_Open_Start_8_To_10.V_5 =RxStrList[5].toInt();
                V_Open_Start_8_To_10.V_6 =RxStrList[6].toInt();
                V_Open_Start_8_To_10.V_7 =RxStrList[7].toInt();
                V_Open_Start_8_To_10.V_8 =RxStrList[8].toInt();

                V_Opening_8_To_10.V_1 =RxStrList[9].toInt();
                V_Opening_8_To_10.V_2 =RxStrList[10].toInt();
                V_Opening_8_To_10.V_3 =RxStrList[11].toInt();
                V_Opening_8_To_10.V_4 =RxStrList[12].toInt();
                V_Opening_8_To_10.V_5 =RxStrList[13].toInt();
                V_Opening_8_To_10.V_6 =RxStrList[14].toInt();
                V_Opening_8_To_10.V_7 =RxStrList[15].toInt();
                V_Opening_8_To_10.V_8 =RxStrList[16].toInt();

                V_Open_End_8_To_10.V_1 =RxStrList[17].toInt();
                V_Open_End_8_To_10.V_2 =RxStrList[18].toInt();
                V_Open_End_8_To_10.V_3 =RxStrList[19].toInt();
                V_Open_End_8_To_10.V_4 =RxStrList[20].toInt();
                V_Open_End_8_To_10.V_5 =RxStrList[21].toInt();
                V_Open_End_8_To_10.V_6 =RxStrList[22].toInt();
                V_Open_End_8_To_10.V_7 =RxStrList[23].toInt();
                V_Open_End_8_To_10.V_8 =RxStrList[24].toInt();
                emit UpdateSetting_Page7();
            }

            if (RxStrList[0] == QString("CloseV7"))
            {
                V_Close_Start_8_To_10.V_1 =RxStrList[1].toInt();
                V_Close_Start_8_To_10.V_2 =RxStrList[2].toInt();
                V_Close_Start_8_To_10.V_3 =RxStrList[3].toInt();
                V_Close_Start_8_To_10.V_4 =RxStrList[4].toInt();
                V_Close_Start_8_To_10.V_5 =RxStrList[5].toInt();
                V_Close_Start_8_To_10.V_6 =RxStrList[6].toInt();
                V_Close_Start_8_To_10.V_7 =RxStrList[7].toInt();
                V_Close_Start_8_To_10.V_8 =RxStrList[8].toInt();

                V_Closing_8_To_10.V_1 =RxStrList[9].toInt();
                V_Closing_8_To_10.V_2 =RxStrList[10].toInt();
                V_Closing_8_To_10.V_3 =RxStrList[11].toInt();
                V_Closing_8_To_10.V_4 =RxStrList[12].toInt();
                V_Closing_8_To_10.V_5 =RxStrList[13].toInt();
                V_Closing_8_To_10.V_6 =RxStrList[14].toInt();
                V_Closing_8_To_10.V_7 =RxStrList[15].toInt();
                V_Closing_8_To_10.V_8 =RxStrList[16].toInt();

                V_Close_End_8_To_10.V_1 =RxStrList[17].toInt();
                V_Close_End_8_To_10.V_2 =RxStrList[18].toInt();
                V_Close_End_8_To_10.V_3 =RxStrList[19].toInt();
                V_Close_End_8_To_10.V_4 =RxStrList[20].toInt();
                V_Close_End_8_To_10.V_5 =RxStrList[21].toInt();
                V_Close_End_8_To_10.V_6 =RxStrList[22].toInt();
                V_Close_End_8_To_10.V_7 =RxStrList[23].toInt();
                V_Close_End_8_To_10.V_8 =RxStrList[24].toInt();
                emit UpdateSetting_Page7();
            }

            if (RxStrList[0] == QString("OpenV8"))
             {
                 V_Open_Start_10_To_12.V_1 =RxStrList[1].toInt();
                 V_Open_Start_10_To_12.V_2 =RxStrList[2].toInt();
                 V_Open_Start_10_To_12.V_3 =RxStrList[3].toInt();
                 V_Open_Start_10_To_12.V_4 =RxStrList[4].toInt();
                 V_Open_Start_10_To_12.V_5 =RxStrList[5].toInt();
                 V_Open_Start_10_To_12.V_6 =RxStrList[6].toInt();
                 V_Open_Start_10_To_12.V_7 =RxStrList[7].toInt();
                 V_Open_Start_10_To_12.V_8 =RxStrList[8].toInt();

                 V_Opening_10_To_12.V_1 =RxStrList[9].toInt();
                 V_Opening_10_To_12.V_2 =RxStrList[10].toInt();
                 V_Opening_10_To_12.V_3 =RxStrList[11].toInt();
                 V_Opening_10_To_12.V_4 =RxStrList[12].toInt();
                 V_Opening_10_To_12.V_5 =RxStrList[13].toInt();
                 V_Opening_10_To_12.V_6 =RxStrList[14].toInt();
                 V_Opening_10_To_12.V_7 =RxStrList[15].toInt();
                 V_Opening_10_To_12.V_8 =RxStrList[16].toInt();

                 V_Open_End_10_To_12.V_1 =RxStrList[17].toInt();
                 V_Open_End_10_To_12.V_2 =RxStrList[18].toInt();
                 V_Open_End_10_To_12.V_3 =RxStrList[19].toInt();
                 V_Open_End_10_To_12.V_4 =RxStrList[20].toInt();
                 V_Open_End_10_To_12.V_5 =RxStrList[21].toInt();
                 V_Open_End_10_To_12.V_6 =RxStrList[22].toInt();
                 V_Open_End_10_To_12.V_7 =RxStrList[23].toInt();
                 V_Open_End_10_To_12.V_8 =RxStrList[24].toInt();
                 emit UpdateSetting_Page8();
             }

             if (RxStrList[0] == QString("CloseV8"))
             {
                 V_Close_Start_10_To_12.V_1 =RxStrList[1].toInt();
                 V_Close_Start_10_To_12.V_2 =RxStrList[2].toInt();
                 V_Close_Start_10_To_12.V_3 =RxStrList[3].toInt();
                 V_Close_Start_10_To_12.V_4 =RxStrList[4].toInt();
                 V_Close_Start_10_To_12.V_5 =RxStrList[5].toInt();
                 V_Close_Start_10_To_12.V_6 =RxStrList[6].toInt();
                 V_Close_Start_10_To_12.V_7 =RxStrList[7].toInt();
                 V_Close_Start_10_To_12.V_8 =RxStrList[8].toInt();

                 V_Closing_10_To_12.V_1 =RxStrList[9].toInt();
                 V_Closing_10_To_12.V_2 =RxStrList[10].toInt();
                 V_Closing_10_To_12.V_3 =RxStrList[11].toInt();
                 V_Closing_10_To_12.V_4 =RxStrList[12].toInt();
                 V_Closing_10_To_12.V_5 =RxStrList[13].toInt();
                 V_Closing_10_To_12.V_6 =RxStrList[14].toInt();
                 V_Closing_10_To_12.V_7 =RxStrList[15].toInt();
                 V_Closing_10_To_12.V_8 =RxStrList[16].toInt();

                 V_Close_End_10_To_12.V_1 =RxStrList[17].toInt();
                 V_Close_End_10_To_12.V_2 =RxStrList[18].toInt();
                 V_Close_End_10_To_12.V_3 =RxStrList[19].toInt();
                 V_Close_End_10_To_12.V_4 =RxStrList[20].toInt();
                 V_Close_End_10_To_12.V_5 =RxStrList[21].toInt();
                 V_Close_End_10_To_12.V_6 =RxStrList[22].toInt();
                 V_Close_End_10_To_12.V_7 =RxStrList[23].toInt();
                 V_Close_End_10_To_12.V_8 =RxStrList[24].toInt();
                 qDebug() << "RxStrList: " << RxStrList <<"\n";
                 emit UpdateSetting_Page8();
             }

             if (RxStrList[0] == QString("ClosePitch"))
             {
                 V_Close_Start_Test_Pitch.V_1 =RxStrList[1].toInt();
                 V_Close_Start_Test_Pitch.V_2 =RxStrList[2].toInt();
                 V_Close_Start_Test_Pitch.V_3 =RxStrList[3].toInt();
                 V_Close_Start_Test_Pitch.V_4 =RxStrList[4].toInt();
                 V_Close_Start_Test_Pitch.V_5 =RxStrList[5].toInt();
                 V_Close_Start_Test_Pitch.V_6 =RxStrList[6].toInt();
                 V_Close_Start_Test_Pitch.V_7 =RxStrList[7].toInt();
                 V_Close_Start_Test_Pitch.V_8 =RxStrList[8].toInt();

                 V_Closing_Test_Pitch.V_1 =RxStrList[9].toInt();
                 V_Closing_Test_Pitch.V_2 =RxStrList[10].toInt();
                 V_Closing_Test_Pitch.V_3 =RxStrList[11].toInt();
                 V_Closing_Test_Pitch.V_4 =RxStrList[12].toInt();
                 V_Closing_Test_Pitch.V_5 =RxStrList[13].toInt();
                 V_Closing_Test_Pitch.V_6 =RxStrList[14].toInt();
                 V_Closing_Test_Pitch.V_7 =RxStrList[15].toInt();
                 V_Closing_Test_Pitch.V_8 =RxStrList[16].toInt();

                 V_Close_End_Test_Pitch.V_1 =RxStrList[17].toInt();
                 V_Close_End_Test_Pitch.V_2 =RxStrList[18].toInt();
                 V_Close_End_Test_Pitch.V_3 =RxStrList[19].toInt();
                 V_Close_End_Test_Pitch.V_4 =RxStrList[20].toInt();
                 V_Close_End_Test_Pitch.V_5 =RxStrList[21].toInt();
                 V_Close_End_Test_Pitch.V_6 =RxStrList[22].toInt();
                 V_Close_End_Test_Pitch.V_7 =RxStrList[23].toInt();
                 V_Close_End_Test_Pitch.V_8 =RxStrList[24].toInt();

                 qDebug() << "RxStrList: " << RxStrList <<"\n";
                 emit UpdateSetting_Page_Test_Pitch();
             }

             if (RxStrList[0] == QString("OpenPitch"))
             {
                 V_Open_Start_Test_Pitch.V_1 =RxStrList[1].toInt();
                 V_Open_Start_Test_Pitch.V_2 =RxStrList[2].toInt();
                 V_Open_Start_Test_Pitch.V_3 =RxStrList[3].toInt();
                 V_Open_Start_Test_Pitch.V_4 =RxStrList[4].toInt();
                 V_Open_Start_Test_Pitch.V_5 =RxStrList[5].toInt();
                 V_Open_Start_Test_Pitch.V_6 =RxStrList[6].toInt();
                 V_Open_Start_Test_Pitch.V_7 =RxStrList[7].toInt();
                 V_Open_Start_Test_Pitch.V_8 =RxStrList[8].toInt();

                 V_Opening_Test_Pitch.V_1 =RxStrList[9].toInt();
                 V_Opening_Test_Pitch.V_2 =RxStrList[10].toInt();
                 V_Opening_Test_Pitch.V_3 =RxStrList[11].toInt();
                 V_Opening_Test_Pitch.V_4 =RxStrList[12].toInt();
                 V_Opening_Test_Pitch.V_5 =RxStrList[13].toInt();
                 V_Opening_Test_Pitch.V_6 =RxStrList[14].toInt();
                 V_Opening_Test_Pitch.V_7 =RxStrList[15].toInt();
                 V_Opening_Test_Pitch.V_8 =RxStrList[16].toInt();

                 V_Open_End_Test_Pitch.V_1 =RxStrList[17].toInt();
                 V_Open_End_Test_Pitch.V_2 =RxStrList[18].toInt();
                 V_Open_End_Test_Pitch.V_3 =RxStrList[19].toInt();
                 V_Open_End_Test_Pitch.V_4 =RxStrList[20].toInt();
                 V_Open_End_Test_Pitch.V_5 =RxStrList[21].toInt();
                 V_Open_End_Test_Pitch.V_6 =RxStrList[22].toInt();
                 V_Open_End_Test_Pitch.V_7 =RxStrList[23].toInt();
                 V_Open_End_Test_Pitch.V_7 =RxStrList[24].toInt();

                 qDebug() << "RxStrList: " << RxStrList <<"\n";
                // emit UpdateSetting_Page_Test_Pitch();
             }

             if (RxStrList[0] == QString("CloseNose"))
             {
                 V_Close_Start_Test_Nose.V_1 =RxStrList[1].toInt();
                 V_Close_Start_Test_Nose.V_2 =RxStrList[2].toInt();
                 V_Close_Start_Test_Nose.V_3 =RxStrList[3].toInt();
                 V_Close_Start_Test_Nose.V_4 =RxStrList[4].toInt();
                 V_Close_Start_Test_Nose.V_5 =RxStrList[5].toInt();
                 V_Close_Start_Test_Nose.V_6 =RxStrList[6].toInt();
                 V_Close_Start_Test_Nose.V_7 =RxStrList[7].toInt();
                 V_Close_Start_Test_Nose.V_8 =RxStrList[8].toInt();

                 V_Closing_Test_Nose.V_1 =RxStrList[9].toInt();
                 V_Closing_Test_Nose.V_2 =RxStrList[10].toInt();
                 V_Closing_Test_Nose.V_3 =RxStrList[11].toInt();
                 V_Closing_Test_Nose.V_4 =RxStrList[12].toInt();
                 V_Closing_Test_Nose.V_5 =RxStrList[13].toInt();
                 V_Closing_Test_Nose.V_6 =RxStrList[14].toInt();
                 V_Closing_Test_Nose.V_7 =RxStrList[15].toInt();
                 V_Closing_Test_Nose.V_8 =RxStrList[16].toInt();

                 V_Close_End_Test_Nose.V_1 =RxStrList[17].toInt();
                 V_Close_End_Test_Nose.V_2 =RxStrList[18].toInt();
                 V_Close_End_Test_Nose.V_3 =RxStrList[19].toInt();
                 V_Close_End_Test_Nose.V_4 =RxStrList[20].toInt();
                 V_Close_End_Test_Nose.V_5 =RxStrList[21].toInt();
                 V_Close_End_Test_Nose.V_6 =RxStrList[22].toInt();
                 V_Close_End_Test_Nose.V_7 =RxStrList[23].toInt();
                 V_Close_End_Test_Nose.V_8 =RxStrList[24].toInt();

                 qDebug() << "RxStrList: " << RxStrList <<"\n";
                 emit UpdateSetting_Page_Test_Nose();
             }

             if (RxStrList[0] == QString("OpenNose"))
             {
                 V_Open_Start_Test_Nose.V_1 =RxStrList[1].toInt();
                 V_Open_Start_Test_Nose.V_2 =RxStrList[2].toInt();
                 V_Open_Start_Test_Nose.V_3 =RxStrList[3].toInt();
                 V_Open_Start_Test_Nose.V_4 =RxStrList[4].toInt();
                 V_Open_Start_Test_Nose.V_5 =RxStrList[5].toInt();
                 V_Open_Start_Test_Nose.V_6 =RxStrList[6].toInt();
                 V_Open_Start_Test_Nose.V_7 =RxStrList[7].toInt();
                 V_Open_Start_Test_Nose.V_8 =RxStrList[8].toInt();
                 V_Opening_Test_Nose.V_1 =RxStrList[9].toInt();
                 V_Opening_Test_Nose.V_2 =RxStrList[10].toInt();
                 V_Opening_Test_Nose.V_3 =RxStrList[11].toInt();
                 V_Opening_Test_Nose.V_4 =RxStrList[12].toInt();
                 V_Opening_Test_Nose.V_5 =RxStrList[13].toInt();
                 V_Opening_Test_Nose.V_6 =RxStrList[14].toInt();
                 V_Opening_Test_Nose.V_7 =RxStrList[15].toInt();
                 V_Opening_Test_Nose.V_8 =RxStrList[16].toInt();

                 V_Open_End_Test_Nose.V_1 =RxStrList[17].toInt();
                 V_Open_End_Test_Nose.V_2 =RxStrList[18].toInt();
                 V_Open_End_Test_Nose.V_3 =RxStrList[19].toInt();
                 V_Open_End_Test_Nose.V_4 =RxStrList[20].toInt();
                 V_Open_End_Test_Nose.V_5 =RxStrList[21].toInt();
                 V_Open_End_Test_Nose.V_6 =RxStrList[22].toInt();
                 V_Open_End_Test_Nose.V_7 =RxStrList[23].toInt();
                 V_Open_End_Test_Nose.V_8 =RxStrList[24].toInt();

                 //emit UpdateSetting_Page_Test_Nose();
             }

             if (RxStrList[0] == QString("UnlatchNose"))
             {
                 if (rxlistcount>=9)
                 {
                     Time_Pull_Door_Latch_Nose[0]= RxStrList[1].toInt();
                     Time_Pull_Door_Latch_Nose[1]= RxStrList[2].toInt();
                     Time_Pull_Door_Latch_Nose[2]= RxStrList[3].toInt();
                     Time_Pull_Door_Latch_Nose[3]= RxStrList[4].toInt();
                     Time_Pull_Door_Latch_Nose[4]= RxStrList[5].toInt();
                     Time_Pull_Door_Latch_Nose[5]= RxStrList[6].toInt();
                     Time_Pull_Door_Latch_Nose[6]= RxStrList[7].toInt();
                     Time_Pull_Door_Latch_Nose[7]= RxStrList[8].toInt();
                     emit UpdateSetting_Page_Test_Nose();
                 }
             }

             if (RxStrList[0] == QString("UnLatchPitch"))
             {
                 if (rxlistcount>=9)
                 {
                     Time_Pull_Door_Latch_Pitch[0]= RxStrList[1].toInt();
                     Time_Pull_Door_Latch_Pitch[1]= RxStrList[2].toInt();
                     Time_Pull_Door_Latch_Pitch[2]= RxStrList[3].toInt();
                     Time_Pull_Door_Latch_Pitch[3]= RxStrList[4].toInt();
                     Time_Pull_Door_Latch_Pitch[4]= RxStrList[5].toInt();
                     Time_Pull_Door_Latch_Pitch[5]= RxStrList[6].toInt();
                     Time_Pull_Door_Latch_Pitch[6]= RxStrList[7].toInt();
                     Time_Pull_Door_Latch_Pitch[7]= RxStrList[8].toInt();
                     qDebug() << "UnlatchPitch RxStrList: " << RxStrList <<"\n";
                     emit UpdateSetting_Page_Test_Pitch();
                 }
             }
}

/*!
 * \brief ProcessData::checkStrtoNumber
 * \param numberstr
 * \return bool:if numberstr is number format
 */
bool ProcessData::checkStrtoNumber(QString numberstr)
{
    QMessageBox msgBox;
    char *p;
    char *strtmp=(char *)(numberstr.toStdString().c_str());
    double f =std::strtod(strtmp,&p);
    if (*p!=0)
     {
        msgBox.setInformativeText(tr("Not valide floating value."));
        msgBox.exec();
       return false;
     }
    return true;
}

void ProcessData::TimerEvent()
{

    //qDebug() << "emit status is "<< 3;
}

