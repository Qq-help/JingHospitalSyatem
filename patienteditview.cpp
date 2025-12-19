#include "patienteditview.h"
#include "ui_patienteditview.h"
#include <QDebug>
#include <QMessageBox>



PatientEditView::~PatientEditView()
{
    delete ui;
}

PatientEditView::PatientEditView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PatientEditView)
    , m_originalIdCard("")
    , m_isAddMode(true)
{
    ui->setupUi(this);

    // 绑定按钮
    connect(ui->btSave, &QPushButton::clicked, this, &PatientEditView::onBtSaveClicked);
    connect(ui->btCancel, &QPushButton::clicked, this, &PatientEditView::onBtCancelClicked);

    // 修正：设置性别下拉框数据 - 使用正确的值
    ui->cbxPatSex->clear();
    ui->cbxPatSex->addItem("男", 1);  // 修改：男=1
    ui->cbxPatSex->addItem("女", 0);  // 修改：女=0

    // 设置出生日期范围
    ui->dePatDob->setDateRange(QDate(1900, 1, 1), QDate::currentDate());
    ui->dePatDob->setDate(QDate(2000, 1, 1));

    // 修正：设置身高范围（0-250cm）
    ui->sbxPatHeight->setRange(0, 250);
    ui->sbxPatHeight->setValue(170);
    ui->sbxPatHeight->setSuffix(" cm");

    // 设置体重范围
    ui->sbxPatWeight->setRange(0, 300);
    ui->sbxPatWeight->setValue(65);
    ui->sbxPatWeight->setSuffix(" kg");
}

void PatientEditView::setPatientData(const QString &idCard, const QString &name, int sex,
                                     QDate dob, double height, double weight, const QString &mobile)
{
    m_originalIdCard = idCard;
    m_isAddMode = idCard.isEmpty();

    qDebug() << "Setting patient data - idCard:" << idCard << "sex:" << sex;

    // 填充数据到UI
    ui->lePatIdCard->setText(idCard);
    ui->lePatName->setText(name);

    // 修正：设置性别下拉框
    int index = 0; // 默认选择第一项
    for (int i = 0; i < ui->cbxPatSex->count(); i++) {
        if (ui->cbxPatSex->itemData(i).toInt() == sex) {
            index = i;
            break;
        }
    }
    ui->cbxPatSex->setCurrentIndex(index);

    if (dob.isValid()) {
        ui->dePatDob->setDate(dob);
    } else {
        ui->dePatDob->setDate(QDate(2000, 1, 1));
    }

    // 确保身高在合理范围内
    if (height <= 0 || height > 250) {
        height = 170.0;
    }
    ui->sbxPatHeight->setValue(height);

    // 确保体重在合理范围内
    if (weight <= 0 || weight > 300) {
        weight = 65.0;
    }
    ui->sbxPatWeight->setValue(weight);

    ui->lePatMobile->setText(mobile);

    // 新增模式下身份证号可编辑，编辑模式下身份证号只读
    ui->lePatIdCard->setReadOnly(!m_isAddMode);

    // 如果身份证号显示为"6"，说明数据读取有问题
    if (idCard == "6") {
        qDebug() << "WARNING: idCard value is '6', this is likely a database issue";
        // 清空身份证号，让用户重新输入
        ui->lePatIdCard->clear();
        m_isAddMode = true;  // 强制进入新增模式
        ui->lePatIdCard->setReadOnly(false);
    }

    if (m_isAddMode) {
        ui->lePatIdCard->setFocus();
    } else {
        ui->lePatName->setFocus();
    }
}

// 保存按钮逻辑
void PatientEditView::onBtSaveClicked()
{
    // 获取UI输入
    QString idCard = ui->lePatIdCard->text().trimmed();
    QString patName = ui->lePatName->text().trimmed();
    int sex = ui->cbxPatSex->currentData().toInt();
    QDate dob = ui->dePatDob->date();
    double height = ui->sbxPatHeight->value();
    double weight = ui->sbxPatWeight->value();
    QString mobile = ui->lePatMobile->text().trimmed();

    // 验证必填项
    if (idCard.isEmpty()) {
        QMessageBox::warning(this, "提示", "身份证号不能为空！");
        ui->lePatIdCard->setFocus();
        return;
    }

    if (patName.isEmpty()) {
        QMessageBox::warning(this, "提示", "患者姓名不能为空！");
        ui->lePatName->setFocus();
        return;
    }

    // 验证身份证号格式
    if (idCard.length() != 18 && idCard.length() != 15) {
        QMessageBox::warning(this, "提示", "身份证号应为15位或18位！");
        ui->lePatIdCard->setFocus();
        return;
    }

    // 验证出生日期
    if (dob > QDate::currentDate()) {
        QMessageBox::warning(this, "提示", "出生日期不能晚于今天！");
        ui->dePatDob->setFocus();
        return;
    }

    // 验证手机号（如果填写了）
    if (!mobile.isEmpty() && (mobile.length() != 11 || !mobile.startsWith("1"))) {
        QMessageBox::warning(this, "提示", "请输入有效的11位手机号！");
        ui->lePatMobile->setFocus();
        return;
    }

    qDebug() << "PatientEditView: Emitting saveRequested signal";
    emit saveRequested(patName, idCard, sex, dob, height, weight, mobile, m_isAddMode);
}

// 取消按钮
void PatientEditView::onBtCancelClicked()
{
    qDebug() << "PatientEditView: Emitting cancelRequested signal";
    emit cancelRequested();
}
