#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#include <QWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include "patientmanage.h"

class MainWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MainWidget(QWidget *parent = nullptr);
private:
    QStackedWidget* m_stack;
    QWidget* m_homePage;
    PatientManage* m_patientPage;
};

#endif // MAINWIDGET_H
