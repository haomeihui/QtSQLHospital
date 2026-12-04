#ifndef DBHELPER_H
#define DBHELPER_H
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

class DBHelper
{
public:
    static DBHelper* getInstance();
    bool openDB();
    void closeDB();
    bool initTable(); //初始化全部数据表
private:
    DBHelper();
    static DBHelper* m_instance;
    QSqlDatabase m_db;
};

#endif // DBHELPER_H
