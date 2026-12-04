#include <QApplication>
#include "loginwidget.h"
#include "mainwidget.h"
#include "dbhelper.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //打开数据库
    DBHelper::getInstance()->openDB();

    LoginWidget login;
    MainWidget mainWin;
    QObject::connect(&login,&LoginWidget::loginSuccess,[&](){
        login.hide();
        mainWin.show();
    });
    login.show();

    int ret = a.exec();
    DBHelper::getInstance()->closeDB();
    return ret;
}
