#ifndef PATIENTEDITDIALOG_H
#define PATIENTEDITDIALOG_H
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>

struct PatientItem{
    QString id;
    QString idCard;
    QString name;
    int sex;
    QString dob;
    double height;
    double weight;
    QString mobile;
    int age;
};

class PatientEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientEditDialog(QWidget *parent = nullptr);
    void setData(const PatientItem& item);
    PatientItem getData();
private:
    QLineEdit* m_editId;
    QLineEdit* m_editIdCard;
    QLineEdit* m_editName;
    QComboBox* m_cmbSex;
    QDateEdit* m_dateDob;
    QDoubleSpinBox* m_spinHeight;
    QDoubleSpinBox* m_spinWeight;
    QLineEdit* m_editMobile;
    QSpinBox* m_spinAge;
};

#endif // PATIENTEDITDIALOG_H
