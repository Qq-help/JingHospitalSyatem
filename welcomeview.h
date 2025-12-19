#ifndef WELCOMEVIEW_H
#define WELCOMEVIEW_H

#include <QWidget>

namespace Ui {
class WelcomeView;
}

class WelcomeView : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeView(QWidget *parent = nullptr);
    ~WelcomeView();

signals:
    void patientManageRequested();   // 患者管理请求信号
    void departmentManageRequested(); // 科室管理请求信号
    void doctorManageRequested();     // 医生管理请求信号


private:
    Ui::WelcomeView *ui;
};

#endif // WELCOMEVIEW_H
