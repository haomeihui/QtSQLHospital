#include "mainwidget.h"
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QPushbutton>
#include <QLabel>

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
{
    m_stack = new QStackedWidget(this);
    //首页功能选择页面
    m_homePage = new QWidget;
    QHBoxLayout* homeLay = new QHBoxLayout(m_homePage);
    QPushButton* btnDept = new QPushButton("科室管理");
    QPushButton* btnDoc = new QPushButton("医生管理");
    QPushButton* btnPat = new QPushButton("患者管理");
    homeLay->addWidget(btnDept);
    homeLay->addWidget(btnDoc);
    homeLay->addWidget(btnPat);

    //底部显示学号姓名
    QLabel* infoLabel = new QLabel("学号：2023xxxx 姓名：张三");
    QVBoxLayout* vHome = new QVBoxLayout;
    vHome->addLayout(homeLay);
    vHome->addStretch();
    vHome->addWidget(infoLabel);
    m_homePage->setLayout(vHome);

    m_patientPage = new PatientManage;

    m_stack->addWidget(m_homePage);
    m_stack->addWidget(m_patientPage);
    m_stack->setCurrentWidget(m_homePage);

    QVBoxLayout* mainLay = new QVBoxLayout(this);
    mainLay->addWidget(m_stack);

    connect(btnPat,&QPushButton::clicked,[=](){
        m_stack->setCurrentWidget(m_patientPage);
    });
}