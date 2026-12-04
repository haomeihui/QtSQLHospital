#include "dbhelper.h"

DBHelper* DBHelper::m_instance = nullptr;

DBHelper::DBHelper()
{

}

DBHelper *DBHelper::getInstance()
{
    if(m_instance == nullptr){
        m_instance = new DBHelper();
    }
    return m_instance;
}

bool DBHelper::openDB()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("hospital.db");
    if(!m_db.open()){
        QMessageBox::critical(nullptr,"数据库错误",m_db.lastError().text());
        qDebug() << "数据库连接失败：" << m_db.lastError().text();
        return false;
    }
    qDebug() << "数据库连接成功";
    return initTable();
}

void DBHelper::closeDB()
{
    if(m_db.isOpen())
        m_db.close();
}

bool DBHelper::initTable()
{
    QSqlQuery q;
    //用户表 User
    q.exec(R"(CREATE TABLE IF NOT EXISTS User (
        ID TEXT PRIMARY KEY,
        FULLNAME TEXT,
        USERNAME TEXT UNIQUE,
        PASSWORD TEXT
    ))");
    //患者 Patient
    q.exec(R"(CREATE TABLE IF NOT EXISTS Patient (
        ID TEXT PRIMARY KEY,
        ID_CARD TEXT,
        NAME TEXT,
        SEX INTEGER,
        DOB TEXT,
        HEIGHT REAL,
        WEIGHT REAL,
        MOBILEPHONE TEXT,
        AGE INTEGER,
        CREATEDTIMESTAMP TEXT
    ))");
    //科室 Department
    q.exec(R"(CREATE TABLE IF NOT EXISTS Department (
        ID TEXT PRIMARY KEY,
        NAME TEXT
    ))");
    //医生 Doctor
    q.exec(R"(CREATE TABLE IF NOT EXISTS Doctor (
        ID TEXT PRIMARY KEY,
        EMPLOYENO TEXT,
        NAME TEXT,
        DEPARTMENT_ID TEXT
    ))");
    //操作历史 History
    q.exec(R"(CREATE TABLE IF NOT EXISTS History (
        ID TEXT PRIMARY KEY,
        USER_ID TEXT,
        EVENT TEXT,
        TIMESTAMP TEXT
    ))");

    //插入默认管理员账号 admin /123456
    q.exec("SELECT * FROM User WHERE USERNAME='admin'");
    if(!q.next()){
        q.exec("INSERT INTO User(ID,FULLNAME,USERNAME,PASSWORD) VALUES('u001','系统管理员','admin','123456')");
    }
    return true;
}
