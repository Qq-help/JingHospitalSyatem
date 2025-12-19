#ifndef DOCTOREDITVIEW_H
#define DOCTOREDITVIEW_H

#include <QWidget>

namespace Ui {
class DoctorEditView;
}

class DoctorEditView : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorEditView(QWidget *parent = nullptr);
    ~DoctorEditView();

    void setDoctorData(const QString &empNo, const QString &name, const QString &deptId);
    QString getOriginalEmpNo() const { return m_originalEmpNo; }

signals:
    void saveRequested(const QString &name, const QString &empNo, const QString &deptId, bool isAddMode);
    void cancelRequested();
    void dataSaved();

private slots:
    void onBtSaveClicked();
    void onBtCancelClicked();

private:
    Ui::DoctorEditView *ui;
    QString m_originalEmpNo;
    bool m_isAddMode;
};

#endif // DOCTOREDITVIEW_H
