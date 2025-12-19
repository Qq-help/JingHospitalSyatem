#ifndef DOCTORVIEW_H
#define DOCTORVIEW_H

#include <QWidget>
#include <QSqlTableModel>

namespace Ui {
class DoctorView;
}

class DoctorView : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorView(QWidget *parent = nullptr);
    ~DoctorView();

    void loadDoctorData();

signals:
    void addDoctorRequested();
    void editDoctorRequested(const QString &id, const QString &name, const QString &empNo, const QString &deptId);
    void deleteDoctorRequested(const QString &id);

private slots:
    void onBtAddClicked();
    void onBtEditClicked();
    void onBtDeleteClicked();
    void onBtSearchClicked();

private:
    Ui::DoctorView *ui;
    QSqlTableModel *model;
};

#endif // DOCTORVIEW_H
