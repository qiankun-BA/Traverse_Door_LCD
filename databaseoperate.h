#ifndef DATABASEOPERATE_H
#define DATABASEOPERATE_H

#include <QObject>
#include <QWidget>
#include <QSqlDatabase>
#include <QDirIterator>
#include  <QStorageInfo>
#include <QDebug>
#include "General.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include <QString>
#include <QDateTime>

class databaseoperate : public QObject
{
    Q_OBJECT
public:
    explicit databaseoperate(QObject *parent = nullptr);

public:

    bool isOpen() const;

    /**
     * @brief Creates a new 'result' table if it doesn't already exist
     * @return true - 'result' table created successfully, false - table not created
     */
    bool createTable(QString tablename);
    /**
     * @brief Add person data to db
     * @param name - name of person to add
     * @return true - person added successfully, false - person not added
     */
    bool addResult(const ResultStruct  setupID);
    bool addSetupID(QString  setupID);
    /**
     * @brief Remove person data from db
     * @param name - name of person to remove.
     * @return true - person removed successfully, false - person not removed
     */
    bool removeSetupID(const QString& setupID);

    /**
     * @brief Check if person of name "name" exists in db
     * @param name - name of person to check.
     * @return true - person exists, false - person does not exist
     */
    bool SetupIDExists(const QString& setupID,QString tt) const;

    /**
     * @brief Print names of all persons in db
     */
    void printAllSetupID() const;

    /**
     * @brief Remove all persons from db
     * @return true - all persons removed successfully, false - not removed
     */
    bool removeAllSetupID();



public:
    QSqlDatabase m_db;

public slots:
    void exportcsv(QString setupID, QString timestart,QString timestop);
    void removeallcsv(void);
    QString copyfiletoUSB(void);
    void updateRecipeDB(SetupStruct,ValveStruct,QString);
    void updateRecipeDB(QString,QString,int, QStringList);
    bool deleteRecipeDB(QString,QString);
    QStringList getRecipe4TT(QString);  //retreive all the recipe name for the selected testtype.
    QStringList getRecipeValue4TTandID(QString setupid, QString tt);
signals:
    void startcopyingcsvfile(int cmdtype,int totalfilenumber);
 //   void copyFileProcess(QString);

private:
    QStringList filedirlist, filenamelist;
    uint32_t fileindex;
};

#endif // DATABASEOPERATE_H
