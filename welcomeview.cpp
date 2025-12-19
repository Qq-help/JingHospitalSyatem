#include "welcomeview.h"
#include "ui_welcomeview.h"
#include <QDebug>

WelcomeView::WelcomeView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WelcomeView)
{
    ui->setupUi(this);

    // 患者管理按钮
    connect(ui->btPatient, &QPushButton::clicked, [=]() {
        qDebug() << "WelcomeView: Patient manage button clicked";
        emit patientManageRequested();
    });

    // 科室管理按钮
    connect(ui->btDepartment, &QPushButton::clicked, [=]() {
        qDebug() << "WelcomeView: Department manage button clicked";
        emit departmentManageRequested();
    });

    // 医生管理按钮
    connect(ui->btDoctor, &QPushButton::clicked, [=]() {
        qDebug() << "WelcomeView: Doctor manage button clicked";
        emit doctorManageRequested();
    });


}

WelcomeView::~WelcomeView()
{
    delete ui;
}
