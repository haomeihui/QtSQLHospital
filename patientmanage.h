#ifndef PATIENTMANAGE_H
#define PATIENTMANAGE_H
#include <QWidget>
#include <QTableView>
#include <QSqlTableModel>
#include <QPushButton>
#include <QLineEdit>

class PatientManage : public QWidget
{
    Q_OBJECT
public:
    explicit PatientManage(QWidget *parent = nullptr);
    void refreshTable();
private slots:
    void slotSearch();
    void slotAdd();
    void slotEdit();
    void slotDelete();
private:
    QTableView* m_tableView;
    QSqlTableModel* m_model;
    QLineEdit* m_editSearch;
};

#endif // PATIENTMANAGE_H
