#include "loginwidget.h"
#include "dbhelper.h"
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QMessageBox>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->setSpacing(12);
    lay->setContentsMargins(80,80,80,80);

    QLabel* title = new QLabel("欢迎使用诊疗测试系统");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:16pt;");

    m_editUser = new QLineEdit;
    m_editUser->setPlaceholderText("用户名");
    m_editUser->setText("admin");

    m_editPwd = new QLineEdit;
    m_editPwd->setPlaceholderText("密码");
    m_editPwd->setEchoMode(QLineEdit::Password);
    m_editPwd->setText("123456");

    QPushButton* btnLogin = new QPushButton("登录");
    QPushButton* btnReg = new QPushButton("注册");

    QHBoxLayout* btnLay = new QHBoxLayout;
    btnLay->addWidget(btnReg);
    btnLay->addWidget(btnLogin);

    lay->addWidget(title);
    lay->addStretch();
    lay->addWidget(new QLabel("用户名:"));
    lay->addWidget(m_editUser);
    lay->addWidget(new QLabel("密码:"));
    lay->addWidget(m_editPwd);
    lay->addLayout(btnLay);
    lay->addStretch();

    connect(btnLogin,&QPushButton::clicked,this,&LoginWidget::onLoginClicked);
}

void LoginWidget::onLoginClicked()
{
    QString user = m_editUser->text().trimmed();
    QString pwd = m_editPwd->text().trimmed();
    if(user.isEmpty()||pwd.isEmpty()){
        QMessageBox::warning(this,"提示","用户名密码不能为空");
        return;
    }
    QSqlQuery q;
    q.prepare("SELECT * FROM User WHERE USERNAME=? AND PASSWORD=?");
    q.addBindValue(user);
    q.addBindValue(pwd);
    q.exec();
    if(q.next()){
        emit loginSuccess();
    }else{
        QMessageBox::warning(this,"登录失败","用户名或者密码错误！");
    }
}
