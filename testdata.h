#ifndef TESTDATA_H
#define TESTDATA_H

#include <QObject>
#include "General.h"
#include <QArrayData>
#include <QDateTime>

class TestData : public QObject
{
    Q_OBJECT
private:
    QVector <SIGSTYPE> m_SigArray;
    SIGSTYPE m_SigSingle;
    bool m_WaitTosave;
public:
    explicit TestData(QObject *parent = nullptr);
    /*!
     * \brief AddPoint
     * \param DispValueStruc: data, status : operation
     * \note 0-initial;1-add data; 2-end and save.
     */
    void AddPoint(DispValueStruc,int8_t status);
    void SaveDatatoCSV(QString);
signals:


public slots:
    /**
     * @brief signaturesave
     * @param int8_t save type; DispValueStruc:data in DispValueStruc format
     * @note Save signature data to csv file.
     */
    void signaturesave(DispValueStruc);


};

#endif // TESTDATA_H
