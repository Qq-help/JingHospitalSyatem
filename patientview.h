#ifndef PATIENTVIEW_H
#define PATIENTVIEW_H

#include "sexdelegate.h"
#include <QWidget>
#include <QSqlTableModel>
#include <QDate>  // 新增：添加 QDate 头文件

namespace Ui {
class PatientView;
}

class PatientView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientView(QWidget *parent = nullptr);
    ~PatientView();

    void loadPatientData();

    // patientview.h 中的信号部分：
signals:
    void addPatientRequested();
    void editPatientRequested(const QString &idCard, const QString &name, int sex,
                              QDate dob, double height, double weight, const QString &mobile);
    void deletePatientRequested(const QString &id);

private slots:
    void onBtSearchClicked();
    void onBtAddClicked();
    void onBtEditClicked();
    void onBtDeleteClicked();

private:
    Ui::PatientView *ui;
    QSqlTableModel *model;
};

#endif // PATIENTVIEW_H
