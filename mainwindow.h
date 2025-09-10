#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTimer>
#include "qcustomplot.h" // the header file of QCustomPlot. Don't forget to add it to your project, if you use an IDE, so it gets compiled.
#include <QtSerialPort/QSerialPort>
#include "processdata.h"
//#include "databaseoperate.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QVideoWidget>
#include <QMediaPlayer>
#include <QtMultimedia>
#include <QSqlRecord>
#include <QTextStream>
#include "tcpserver.h"
#include "inc/global.h"
#include "testdata.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include "miscprocess.h"
#include "src/simplecrypt.h"
//#include <qrencode.h>
//#include <qqrencode.h>
//#include <libqtqrencode_global.h>
#include "inc/qrcodegen.hpp"

//#include "inc/chatserver.h"
//#include <QtBluetooth/qbluetoothdeviceinfo.h>
//#include <QtBluetooth/qbluetoothlocaldevice.h>
//#include <QtBluetooth/qbluetoothuuid.h>

using std::uint8_t;
using qrcodegen::QrCode;
using qrcodegen::QrSegment;

using std::uint8_t;
using qrcodegen::QrCode;
using qrcodegen::QrSegment;

class ChatServer;

static const QString path = "IGLS2DB.db";

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void setupUpdate(QCustomPlot *customPlot);

signals:
 /*   void ResponseReady(QByteArray);
    void SignalupdateEditButton(bool);
    void signaturesave(DispValueStruc);
    void exportcsv(QString,QString,QString);
    void removeallcsv(void);
    void MessageReady(void);*/
//    void USBConStatus(bool);

public slots:
/*    void updatebuttonStatus(int bntstatus);
    void startScreenSaver(void);
    void ResponseDataIn(QByteArray);
    void switchTT();
    void startTest();
    void zeroflow();
    void returntoMainScreen();
    void showMaintenance();
    void downloadIGLS(QString,QString);
 */   /**
     * @brief startcopyingcsvfile
     * @param cmd: 1:start copy; 2:end copy.
     */

private slots:
  void TimerEvent(); /// Call the time event for 100ms period
  void realtimeDataSlot();
  void serialReadyRead();
 // void startcopyingcsvfile(int cmdtype, int totalfilenumber);
 // void clientConnected(const QString &name);
 // void clientDisconnected(const QString &name);
 // void PrepareMessage(void);

//   void copyFileProcess(QString);
/*  void StartclickedSlot();
  void StopclickedSlot();
  void TTclickedSlot();*/
/*  void bracketDataSlot();
  void screenShot();
  void allScreenShots();
*/

 // void readINISetting();
  void writeINISetting(int16_t pagenumb);
  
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

/*    void on_bnt_FlowMin_clicked();

    void on_bnt_PresMin_clicked();

    void on_bnt_FlowMax_clicked();
*/

  void on_chk_autocycle_stateChanged(int arg1);

  void on_Bnt_Next_Page_clicked();

  void on_Bnt_Next_Page_2_clicked();

  void on_spinBox_CycleTime_valueChanged(const QString &arg1);

  void on_cmd_Recipe_Save_clicked();

  void on_spinBox_V_start_12_10_editingFinished();

  void on_spinBox_V_start_4_8_editingFinished();

  void on_spinBox_V_start_8_10_editingFinished();

  void on_spinBox_V_start_0_4_editingFinished();

  void on_spinBox_V_start_N4_0_editingFinished();

  void on_spinBox_V_start_N8_N4_editingFinished();

  void on_spinBox_V_start_N10_N8_editingFinished();

  void on_spinBox_V_start_N12_N10_editingFinished();

  void on_spinBox_V_open_12_10_editingFinished();

  void on_spinBox_V_open_8_10_editingFinished();

  void on_spinBox_V_open_4_8_editingFinished();

  void on_spinBox_V_open_0_4_editingFinished();

  void on_spinBox_V_open_N4_0_editingFinished();

  void on_spinBox_V_open_N8_N4_editingFinished();

  void on_spinBox_V_open_N10_N8_editingFinished();

  void on_spinBox_V_open_N12_N10_editingFinished();

  void on_spinBox_V_end_12_10_editingFinished();

  void on_spinBox_V_end_8_10_editingFinished();

  void on_spinBox_V_end_4_8_editingFinished();

  void on_spinBox_V_end_0_4_editingFinished();

  void on_spinBox_V_end_N4_0_editingFinished();

  void on_spinBox_V_end_N8_N4_editingFinished();

  void on_spinBox_V_end_N10_N8_editingFinished();

  void on_spinBox_V_end_N12_N10_editingFinished();

  void on_spinBox_V_start_close_12_10_editingFinished();

  void on_spinBox_V_start_close_8_10_editingFinished();

  void on_spinBox_V_start_close_4_8_editingFinished();

  void on_spinBox_V_start_close_0_4_editingFinished();

  void on_spinBox_V_start_close_N4_0_editingFinished();

  void on_spinBox_V_start_close_N8_N4_editingFinished();

  void on_spinBox_V_start_close_N10_N8_editingFinished();

  void on_spinBox_V_start_close_N12_N10_editingFinished();

  void on_spinBox_V_close_10_12_editingFinished();

  void on_spinBox_V_close_8_10_editingFinished();

  void on_spinBox_V_close_4_8_editingFinished();

  void on_spinBox_V_close_0_4_editingFinished();

  void on_spinBox_V_close_N4_0_editingFinished();

  void on_spinBox_V_close_N8_N4_editingFinished();

  void on_spinBox_V_close_N10_N8_editingFinished();

  void on_spinBox_V_close_N12_N10_editingFinished();

  void on_spinBox_V_End_Close_10_12_editingFinished();

  void on_spinBox_V_End_close_8_10_editingFinished();

  void on_spinBox_V_End_close_4_8_editingFinished();

  void on_spinBox_V_End_close_0_4_editingFinished();

  void on_spinBox_V_End_close_N4_0_editingFinished();

  void on_spinBox_V_End_close_N8_N4_editingFinished();

  void on_spinBox_V_End_close_N10_N8_editingFinished();

  void on_spinBox_V_End_close_N12_N10_editingFinished();

  void on_cmd_RecipeUpload_clicked();

  void on_Bnt_Next_Page_4_clicked();

  void on_cmd_Download_clicked();
  void on_cmd_Download_2_clicked();
  void on_cmd_Download_3_clicked();
  void on_cmd_Download_4_clicked();
  void on_cmd_Download_5_clicked();
  void on_cmd_Download_6_clicked();
  void on_cmd_Download_7_clicked();
  void on_cmd_Download_8_clicked();


  void on_Bnt_Next_Page_5_clicked();


  void on_cmd_RecipeUpload_2_clicked();
  void on_cmd_RecipeUpload_3_clicked();
  void on_cmd_RecipeUpload_4_clicked();
  void on_cmd_RecipeUpload_5_clicked();
  void on_cmd_RecipeUpload_6_clicked();
  void on_cmd_RecipeUpload_7_clicked();
  void on_cmd_RecipeUpload_8_clicked();


  void on_Bnt_Next_Page_3_clicked();

  void on_Bnt_Next_Page_6_clicked();

  void on_Bnt_Next_Page_7_clicked();

  void on_cmd_return_clicked();

  void on_cmd_error_clicked();

  void on_cmd_BraunOP_clicked();

  void on_cmd_N12_N10_clicked();

  void on_cmd_N10_N8_clicked();

  void on_cmd_N8_N5_clicked();

  void on_cmd_N5_0_clicked();

  void on_cmd_0_5_clicked();

  void on_cmd_5_8_clicked();

  void on_cmd_8_10_clicked();

  void on_cmd_10_12_clicked();

  void on_cmd_Save_Log_clicked();

  void on_cmd_return_2_clicked();

  void on_cmd_return_3_clicked();

  void on_cmd_return_4_clicked();

  void on_cmd_return_5_clicked();

  void on_cmd_return_6_clicked();

  void on_cmd_return_7_clicked();

  void on_cmd_return_8_clicked();

  void on_cmd_return_9_clicked();

  void on_cmd_Recipe_Save_2_clicked();
  void on_cmd_Recipe_Save_3_clicked();
  void on_cmd_Recipe_Save_4_clicked();
  void on_cmd_Recipe_Save_5_clicked();
  void on_cmd_Recipe_Save_6_clicked();
  void on_cmd_Recipe_Save_7_clicked();
  void on_cmd_Recipe_Save_8_clicked();


  void on_cmd_Clear_Log_clicked();

  void on_cmd_Run_clicked();

  bool CheckUSBDriveStatus();
//  void on_chk_Use_Virtual_Keyboard_stateChanged(int arg1);

  void on_cmd_RecipeUpload_9_clicked();

  void on_cmd_Nose_Angle_2_clicked();

  void on_cmd_Nose_Angle_clicked();

  void on_cmd_return_Pitch_Angle_Test_clicked();

  void on_cmd_return_Nose_Angle_Test_clicked();

  void on_cmd_RecipeUpload_Pitch_Angle_Test_clicked();

  void on_cmd_RecipeUpload_Nose_Angle_Test_clicked();

  void on_cmd_Pitch_Angle_clicked();

  void on_cmd_Recipe_Save_Pitch_Angle_Test_clicked();

  void on_cmd_Download_Pitch_Angle_Test_clicked();

  void on_cmd_Download_Nose_Angle_Test_clicked();

  void on_cmd_Recipe_Save_Nose_Angle_Test_clicked();

  void on_Bnt_LOG_Page_clicked();

  void on_cmd_Save_Log_2_clicked();

  void on_cmd_return_10_clicked();

  void on_stackedWidget_currentChanged(int arg1);

  void on_cmd_Clear_Log_2_clicked();

  
public:
 //       databaseoperate cDbManager;//("/home/pi/IGLS2LCD/IGLS2LCD.db");

private:
  QTimer dataTimer;
  bool m_Use_Virtual_Keyboard;
    bool m_UpdateFileExit =false;
    bool _moved = false;
    int _lastDiff = 0;
    QString m_strBarcoderead="";
//  QVideoWidget* mVW;
//  QMediaPlayer* mplayer;
    bool m_connectedbefore;
    int m_copycount;
    QString m_filename;
    QString setupid, timestart, timestop;
  bool m_startcopycsv;
  MiscProcess miscprocess;
  void SaveEven2File(bool boardEvent);
  void PlaySound(short);
  void reseticon(QString language);
  void intialSerialPort();
  void ArrowbntShowHide(int pageindex);
  void updateLanguage(QString);
  void copySpintoItem(qint8);
  void zoomGraph(bool);
  void playclicksound(void);
  void PIMsgbox(QString);
  void ReadAllValveInfo(void);
  bool removezipfile(void);
  void setupBLE(void);
  void readINISetting(void);
  void downloadtoboard(int col, int row, int page, int value);
  void Download_Test_Page_to_Board (int col, int row, int group, int value);
  void downloadpage1(int itemindex);
  void downloadpage2(int itemindex);
  void downloadpage3(int itemindex);
  void downloadpage4(int itemindex);
  void downloadpage5(int itemindex);
  void downloadpage6(int itemindex);
  void downloadpage7(int itemindex);
  void downloadpage8(int itemindex);
  void downloadpage_pitch_test(int itemindex);
  void downloadpage_nose_test(int itemindex);
  void downloadpage_pitch_test_Unlatch_Time(int itemindex);
  void downloadpage_nose_test_Unlatch_Time(int itemindex);
  void show_error_msg(QString error_int);
  void show_Door_Stat(QString door_stat);
  void RecordLog(QString);

  int16_t m_Page1_download_index;
  int16_t m_Page2_download_index;
  int16_t m_Page3_download_index;
  int16_t m_Page4_download_index;
  int16_t m_Page5_download_index;
  int16_t m_Page6_download_index;
  int16_t m_Page7_download_index;
  int16_t m_Page8_download_index;
  int16_t m_Page_Pitch_Test_download_index;
  int16_t m_Page_Nose_Test_download_index;
  int16_t m_Page_Pitch_Test_Unlatch_Time_download_index;
  int16_t m_Page_Nose_Test_Unlatch_Time_download_index;

  QSerialPort *serial;
  QString sqlstring;
    Ui::MainWindow *ui;
    QString demoName;
 //   QTimer dataTimer;
    QCPItemTracer *itemDemoPhaseTracer;
    int currentDemoIndex;
    ProcessData cProcessData;

    int m_pageindex;
    uint TimeoutCounts;
    ResultStruct STResult;

 //   QMediaPlayer* player ;
    void updateStartBtnIcon(DispValueStruc predispvaluestruct,DispValueStruc dispvaluestruct);
    QString escapedCSV(QString unexc);

    bool m_usbdrivestatus;
//    QPoint origPoint, endPoint;
    qint64 m_testInteval;
    bool m_LCDStart;
    qint8 m_editsetting;
    QString m_strLimits[5];
    qint32 m_downloadCount;
    bool m_zoomfull;
//    QMediaPlayer *sound;
    bool CreateQRcode(ResultStruct);
    bool m_hidewarning;
    bool m_preparereboot=false;
    qint16 m_rebootpreparecount;
//    ChatServer *server;
    QString localName;

    void Enablebuttons(bool);
protected:
    bool event(QEvent *event) override;
//    void changeEvent(QEvent * event) override;

};
#endif // MAINWINDOW_H
