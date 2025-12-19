#ifndef MASTERVIEW_H
#define MASTERVIEW_H

#include <QWidget>
#include <QDate>

namespace Ui {
class MasterView;
}

class LoginView;
class WelcomeView;
class DepartmentView;
class DepartmentEditView;
class DoctorView;
class DoctorEditView;
class PatientView;
class PatientEditView;

class MasterView : public QWidget
{
    Q_OBJECT

public:
    explicit MasterView(QWidget *parent = nullptr);
    ~MasterView();

    // 页面跳转函数
    void goLoginView();
    void goWelcomeView();
    void goDepartmentView();
    void goDepartmentEditView();
    void goDoctorView();
    void goDoctorEditView();
    void goPatientView();
    void goPatientEditView();

    // 数据设置函数 - 修改：setDoctorEditData 现在只需要3个参数
    void setDepartmentEditData(const QString &id, const QString &name);
    void setDoctorEditData(const QString &empNo, const QString &name, const QString &deptId);
    void setPatientEditData(const QString &idCard, const QString &name, int sex,
                            const QDate &dob, double height, double weight, const QString &mobile);

private:
    Ui::MasterView *ui;

    // 各个页面指针
    LoginView *loginView;
    WelcomeView *welcomeView;
    DepartmentView *departmentView;
    DepartmentEditView *departmentEditView;
    DoctorView *doctorView;
    DoctorEditView *doctorEditView;
    PatientView *patientView;
    PatientEditView *patientEditView;
};

#endif // MASTERVIEW_H
