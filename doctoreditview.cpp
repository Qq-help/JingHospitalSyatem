#include "doctoreditview.h"
#include "ui_doctoreditview.h"
#include <QDebug>
#include <QMessageBox>

DoctorEditView::DoctorEditView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DoctorEditView)
    , m_originalEmpNo("")
    , m_isAddMode(true)
{
    ui->setupUi(this);


    // 绑定按钮
    connect(ui->btSave, &QPushButton::clicked, this, &DoctorEditView::onBtSaveClicked);
    connect(ui->btCancel, &QPushButton::clicked, this, &DoctorEditView::onBtCancelClicked);
}

DoctorEditView::~DoctorEditView()
{
    delete ui;
}

void DoctorEditView::setDoctorData(const QString &empNo, const QString &name, const QString &deptId)
{
    m_originalEmpNo = empNo;
    m_isAddMode = empNo.isEmpty();

    ui->leDocEmpNo->setText(empNo);
    ui->leDocName->setText(name);
    ui->leDocDeptId->setText(deptId);

    ui->leDocEmpNo->setReadOnly(!m_isAddMode);
    qDebug() << "DoctorEditView: 设置数据 - 工号:" << empNo << "科室ID:" << deptId;
}

// 保存按钮逻辑
void DoctorEditView::onBtSaveClicked()
{
    QString empNo = ui->leDocEmpNo->text().trimmed();
    QString docName = ui->leDocName->text().trimmed();
    QString deptId = ui->leDocDeptId->text().trimmed();

    // 验证必填项
    if (empNo.isEmpty()) {
        QMessageBox::warning(this, "提示", "工号不能为空！");
        return;
    }
    if (docName.isEmpty()) {
        QMessageBox::warning(this, "提示", "医生姓名不能为空！");
        return;
    }

    qDebug() << "DoctorEditView: Emitting saveRequested signal";
    emit saveRequested(docName, empNo, deptId, m_isAddMode);
}

// 取消按钮
void DoctorEditView::onBtCancelClicked()
{
    qDebug() << "DoctorEditView: Emitting cancelRequested signal";
    emit cancelRequested();
}
