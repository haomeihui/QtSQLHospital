#include "patienteditdialog.h"
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDateTime>

PatientEditDialog::PatientEditDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("编辑患者信息");
    QFormLayout* form = new QFormLayout(this);
    m_editId = new QLineEdit;
    m_editIdCard = new QLineEdit;
    m_editName = new QLineEdit;
    m_cmbSex = new QComboBox;
    m_cmbSex->addItems({"女","男"});
    m_dateDob = new QDateEdit(QDate::fromString("2000/1/1","yyyy/M/d"));
    m_dateDob->setDisplayFormat("yyyy/M/d");
    m_spinHeight = new QDoubleSpinBox;
    m_spinHeight->setRange(0,300);
    m_spinWeight = new QDoubleSpinBox;
    m_spinWeight->setRange(0,300);
    m_editMobile = new QLineEdit;
    m_spinAge = new QSpinBox;
    m_spinAge->setRange(0,150);

    form->addRow("ID:",m_editId);
    form->addRow("姓名:",m_editName);
    form->addRow("身份证:",m_editIdCard);
    form->addRow("性别:",m_cmbSex);
    form->addRow("出生日期:",m_dateDob);
    form->addRow("身高:",m_spinHeight);
    form->addRow("体重:",m_spinWeight);
    form->addRow("手机号:",m_editMobile);
    form->addRow("年龄:",m_spinAge);

    QDialogButtonBox* btnBox = new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel);
    connect(btnBox,&QDialogButtonBox::accepted,this,&QDialog::accept);
    connect(btnBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    form->addRow(btnBox);
}

void PatientEditDialog::setData(const PatientItem &item)
{
    m_editId->setText(item.id);
    m_editIdCard->setText(item.idCard);
    m_editName->setText(item.name);
    m_cmbSex->setCurrentIndex(item.sex);
    m_dateDob->setDate(QDate::fromString(item.dob,"yyyy/M/d"));
    m_spinHeight->setValue(item.height);
    m_spinWeight->setValue(item.weight);
    m_editMobile->setText(item.mobile);
    m_spinAge->setValue(item.age);
}

PatientItem PatientEditDialog::getData()
{
    PatientItem p;
    p.id = m_editId->text().trimmed();
    p.idCard = m_editIdCard->text().trimmed();
    p.name = m_editName->text().trimmed();
    p.sex = m_cmbSex->currentIndex();
    p.dob = m_dateDob->date().toString("yyyy/M/d");
    p.height = m_spinHeight->value();
    p.weight = m_spinWeight->value();
    p.mobile = m_editMobile->text().trimmed();
    p.age = m_spinAge->value();
    return p;
}
