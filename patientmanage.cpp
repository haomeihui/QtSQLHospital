#include "patientmanage.h"
#include "patienteditdialog.h"
#include "dbhelper.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QUuid>
#include <QSqlQuery>

PatientManage::PatientManage(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("患者管理");
    QVBoxLayout* vLay = new QVBoxLayout(this);
    QHBoxLayout* topLay = new QHBoxLayout;
    m_editSearch = new QLineEdit;
    QPushButton* btnSearch = new QPushButton("查找");
    QPushButton* btnAdd = new QPushButton("添加");
    QPushButton* btnEdit = new QPushButton("修改");
    QPushButton* btnDel = new QPushButton("删除");

    topLay->addWidget(m_editSearch);
    topLay->addWidget(btnSearch);
    topLay->addWidget(btnAdd);
    topLay->addWidget(btnEdit);
    topLay->addWidget(btnDel);

    m_tableView = new QTableView;
    m_model = new QSqlTableModel(this);
    m_model->setTable("Patient");
    m_tableView->setModel(m_model);
    refreshTable();

    vLay->addLayout(topLay);
    vLay->addWidget(m_tableView);

    connect(btnSearch,&QPushButton::clicked,this,&PatientManage::slotSearch);
    connect(btnAdd,&QPushButton::clicked,this,&PatientManage::slotAdd);
    connect(btnEdit,&QPushButton::clicked,this,&PatientManage::slotEdit);
    connect(btnDel,&QPushButton::clicked,this,&PatientManage::slotDelete);
}

void PatientManage::refreshTable()
{
    m_model->setFilter("");
    m_model->select();
    m_model->setHeaderData(0,Qt::Horizontal,"ID");
    m_model->setHeaderData(1,Qt::Horizontal,"身份证");
    m_model->setHeaderData(2,Qt::Horizontal,"姓名");
    m_model->setHeaderData(3,Qt::Horizontal,"性别");
    m_model->setHeaderData(4,Qt::Horizontal,"出生日期");
    m_model->setHeaderData(5,Qt::Horizontal,"身高");
    m_model->setHeaderData(6,Qt::Horizontal,"体重");
    m_model->setHeaderData(7,Qt::Horizontal,"手机号");
    m_model->setHeaderData(8,Qt::Horizontal,"年龄");
}

void PatientManage::slotSearch()
{
    QString key = m_editSearch->text().trimmed();
    if(key.isEmpty()){
        refreshTable();
        return;
    }
    QString filter = QString("NAME LIKE '%%1%' OR MOBILEPHONE LIKE '%%1%'").arg(key);
    m_model->setFilter(filter);
    bool ok = m_model->select();
    if(!ok){
        QMessageBox::information(this,"查询","没有匹配记录");
    }
}

void PatientManage::slotAdd()
{
    PatientEditDialog dlg(this);
    PatientItem item;
    item.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    dlg.setData(item);
    if(dlg.exec() == QDialog::Accepted){
        PatientItem p = dlg.getData();
        if(p.name.isEmpty()){
            QMessageBox::warning(this,"校验失败","姓名不能为空！");
            return;
        }
        QSqlQuery q;
        q.prepare(R"(INSERT INTO Patient(ID,ID_CARD,NAME,SEX,DOB,HEIGHT,WEIGHT,MOBILEPHONE,AGE,CREATEDTIMESTAMP)
        VALUES(?,?,?,?,?,?,?,?,?,datetime('now')))");
        q.addBindValue(p.id);
        q.addBindValue(p.idCard);
        q.addBindValue(p.name);
        q.addBindValue(p.sex);
        q.addBindValue(p.dob);
        q.addBindValue(p.height);
        q.addBindValue(p.weight);
        q.addBindValue(p.mobile);
        q.addBindValue(p.age);
        if(!q.exec()){
            QMessageBox::critical(this,"新增失败",q.lastError().text());
        }
        refreshTable();
    }
}

void PatientManage::slotEdit()
{
    QModelIndex cur = m_tableView->currentIndex();
    if(!cur.isValid()){
        QMessageBox::warning(this,"提示","请选中一行记录");
        return;
    }
    QString pid = m_model->index(cur.row(),0).data().toString();
    QString name = m_model->index(cur.row(),2).data().toString();
    QString idcard = m_model->index(cur.row(),1).data().toString();
    int sex = m_model->index(cur.row(),3).data().toInt();
    QString dob = m_model->index(cur.row(),4).data().toString();
    double h = m_model->index(cur.row(),5).data().toDouble();
    double w = m_model->index(cur.row(),6).data().toDouble();
    QString mobile = m_model->index(cur.row(),7).data().toString();
    int age = m_model->index(cur.row(),8).data().toInt();

    PatientItem p;
    p.id=pid; p.idCard=idcard; p.name=name; p.sex=sex;
    p.dob=dob; p.height=h; p.weight=w; p.mobile=mobile; p.age=age;

    PatientEditDialog dlg(this);
    dlg.setData(p);
    if(dlg.exec() == QDialog::Accepted){
        PatientItem newP = dlg.getData();
        QSqlQuery q;
        q.prepare(R"(UPDATE Patient SET ID_CARD=?,NAME=?,SEX=?,DOB=?,HEIGHT=?,WEIGHT=?,MOBILEPHONE=?,AGE=? WHERE ID=?)");
        q.addBindValue(newP.idCard);
        q.addBindValue(newP.name);
        q.addBindValue(newP.sex);
        q.addBindValue(newP.dob);
        q.addBindValue(newP.height);
        q.addBindValue(newP.weight);
        q.addBindValue(newP.mobile);
        q.addBindValue(newP.age);
        q.addBindValue(newP.id);
        q.exec();
        refreshTable();
    }
}

void PatientManage::slotDelete()
{
    QModelIndex cur = m_tableView->currentIndex();
    if(!cur.isValid()){
        QMessageBox::warning(this,"提示","请选中要删除记录");
        return;
    }
    auto ret = QMessageBox::question(this,"确认删除","确定删除这条患者记录？",QMessageBox::Yes|QMessageBox::No);
    if(ret != QMessageBox::Yes)
        return;
    QString pid = m_model->index(cur.row(),0).data().toString();
    QSqlQuery q;
    q.prepare("DELETE FROM Patient WHERE ID=?");
    q.addBindValue(pid);
    q.exec();
    refreshTable();
}
