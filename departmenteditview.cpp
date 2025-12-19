#include "departmenteditview.h"
#include "ui_departmenteditview.h"
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include "dbmanager.h"
#include <QDebug>

DepartmentEditView::DepartmentEditView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepartmentEditView)
    , m_deptId("")
    , m_isAddMode(false)
{
    ui->setupUi(this);

    // 连接按钮到槽函数
    connect(ui->btSave, &QPushButton::clicked, this, &DepartmentEditView::onBtSaveClicked);
    connect(ui->btCancel, &QPushButton::clicked, this, &DepartmentEditView::onBtCancelClicked);
}

DepartmentEditView::~DepartmentEditView()
{
    delete ui;
}

void DepartmentEditView::setDeptData(const QString &id, const QString &name)
{
    m_deptId = id;
    m_isAddMode = id.isEmpty();
    ui->leDeptId->setText(id);
    ui->leDeptId->setReadOnly(!m_isAddMode);
    ui->leDeptName->setText(name);
}

void DepartmentEditView::onBtSaveClicked()
{
    QString deptId = ui->leDeptId->text().trimmed();
    QString deptName = ui->leDeptName->text().trimmed();

    if (deptId.isEmpty()) {
        QMessageBox::warning(this, "提示", "科室ID不能为空！");
        return;
    }
    if (deptName.isEmpty()) {
        QMessageBox::warning(this, "提示", "科室名称不能为空！");
        return;
    }

    // 发射保存请求信号，让 MasterView 处理数据库操作
    qDebug() << "DepartmentEditView: Emitting saveRequested signal";
    emit saveRequested(deptId, deptName, m_isAddMode);
}

void DepartmentEditView::onBtCancelClicked()
{
    qDebug() << "DepartmentEditView: Emitting cancelRequested signal";
    emit cancelRequested();
}
