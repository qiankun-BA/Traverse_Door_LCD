#include "testdata.h"
#include <QFile>

TestData::TestData(QObject *parent) : QObject(parent)
{
    m_WaitTosave = false;
    m_SigArray.resize(1);
}

/*!
 * \brief AddPoint
 * \param DispValueStruc: data, status : operation
 * \note 0-initial;1-add data; 2-end and save.
 */
void TestData::AddPoint(DispValueStruc, int8_t status)
{

}

void TestData::SaveDatatoCSV(QString filename)
{
    int i =0;
    qDebug()<<"Start save.";
    QFile file(filename);

    //qDebug()<<filename;
    if (file.open(QFile::WriteOnly|QFile::Truncate))
    {
        QTextStream stream(&file);
        stream << "time; flow; pressure";
        stream<< "\t"  << "\n"; // this writes first line with two columns
        while (i<m_SigArray.size())
        {
         //   qDebug()<<m_SigArray.size();
            stream << QString::number(m_SigArray[i].time) << ";";
            stream << m_SigArray[i].flowreading << ";";
            stream << m_SigArray[i].pressurereading << ";";
            stream << m_SigArray[i].steps << ";";
            stream << m_SigArray[i].status << ";";
            stream<< "\t"  << "\n"; // this writes first line with two columns
            i++;
        }
        file.close();
    }
}

/**stream << m_SigArray[i].pressurereading << ";";
 * @brief TestData::signaturesave
 * @param displayvalue
 */
void TestData::signaturesave(DispValueStruc displayvalue)
{
    QString filename;
    QDateTime datetime =QDateTime::currentDateTime();
    QString formattedtime= datetime.toString("yyyy-MM-dd-hh-mm-ss");
    int32_t arraylength = m_SigArray.size();
    if ((m_SigSingle.time == 0) && (m_WaitTosave))
    {
        filename = "/home/pi/IGLS2LCD/signature/"+displayvalue.SetupID+"-"+ formattedtime + ".csv";
        SaveDatatoCSV(filename);
        qDebug()<<"save sig" ;
        m_WaitTosave = false;
    }
    if ((m_SigSingle.time == 0) && (displayvalue.time>0))                                                              //intial sig file
    {
        m_SigArray.resize(1);
        //qDebug()<<m_SigArray.size();
        qDebug()<<"ini sig";
    }
    if ((m_SigSingle.time > 0) && (displayvalue.time==0))                                                               //save sig file
    {

        if ((m_WaitTosave == false) && (m_SigSingle.status != displayvalue.strStatus))
        {
            m_WaitTosave = true;
            //qDebug()<<arraylength;
            m_SigArray[arraylength-1].status = displayvalue.strStatus;
            m_SigArray[arraylength-1].steps = displayvalue.strSteps;
        }
    }
    if ((m_SigSingle.time > 0) && (displayvalue.time>m_SigSingle.time))                                                 //add sig data
    {
        m_SigArray.resize(arraylength+1);
        m_SigArray[arraylength].flowreading = displayvalue.strFlowReading;
        m_SigArray[arraylength].pressurereading = displayvalue.strPress;
        m_SigArray[arraylength].time = displayvalue.time;
        m_SigArray[arraylength].steps = displayvalue.strSteps;
        m_SigArray[arraylength].status = displayvalue.strStatus;
        qDebug()<<"add sig";
    }
//    qDebug()<<"m_SigSingle.time="<<m_SigSingle.time<<";"<<displayvalue.strTime <<";"<<displayvalue.strStatus << ";"<<displayvalue.strSteps <<arraylength;
    if((displayvalue.time >=0) && (displayvalue.time <100000) ) //< 0 ? 0:displayvalue.time ;
        m_SigSingle.time = displayvalue.time;
}
