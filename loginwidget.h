#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);
signals:
    void loginSuccess(); //登录成功，切换主页面
private slots:
    void onLoginClicked();
private:
    QLineEdit* m_editUser;
    QLineEdit* m_editPwd;
};

#endif // LOGINWIDGET_H
