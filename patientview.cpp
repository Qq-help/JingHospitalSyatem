#include "patientview.h"
#include "ui_patientview.h"
#include <QMessageBox>
#include <QSqlQuery>
#include "dbmanager.h"
#include <QSqlRecord>
#include <QDebug>

PatientView::PatientView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PatientView)
{
    ui->setupUi(this);

    // 初始化数据模型
    model = new QSqlTableModel(this);
    model->setTable("Patient");
    model->select();

    // 设置表头 - 按照正确顺序
    model->setHeaderData(model->fieldIndex("ID"), Qt::Horizontal, "患者ID");
    model->setHeaderData(model->fieldIndex("NAME"), Qt::Horizontal, "患者姓名");
    model->setHeaderData(model->fieldIndex("ID_CARD"), Qt::Horizontal, "身份证号");
    model->setHeaderData(model->fieldIndex("SEX"), Qt::Horizontal, "性别");
    model->setHeaderData(model->fieldIndex("DOB"), Qt::Horizontal, "出生日期");
    model->setHeaderData(model->fieldIndex("HEIGHT"), Qt::Horizontal, "身高(cm)");
    model->setHeaderData(model->fieldIndex("WEIGHT"), Qt::Horizontal, "体重(kg)");
    model->setHeaderData(model->fieldIndex("MOBILEPHONE"), Qt::Horizontal, "手机号");

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 应用性别委托
    ui->tableView->setItemDelegateForColumn(model->fieldIndex("SEX"), new SexDelegate(this));

    // 隐藏不需要的列（AGE, CREATED_TIMESTAMP等）
    int ageCol = model->fieldIndex("AGE");
    if (ageCol >= 0) {
        ui->tableView->hideColumn(ageCol);
    }
    int tsCol = model->fieldIndex("CREATED_TIMESTAMP");
    if (tsCol >= 0) {
        ui->tableView->hideColumn(tsCol);
    }

    connect(ui->btAdd, &QPushButton::clicked, this, &PatientView::onBtAddClicked);
    connect(ui->btEdit, &QPushButton::clicked, this, &PatientView::onBtEditClicked);
    connect(ui->btDelete, &QPushButton::clicked, this, &PatientView::onBtDeleteClicked);
    connect(ui->btSearch, &QPushButton::clicked, this, &PatientView::onBtSearchClicked);
    connect(ui->leSearch, &QLineEdit::returnPressed, this, &PatientView::onBtSearchClicked);
}

PatientView::~PatientView()
{
    delete model;
    delete ui;
}

void PatientView::loadPatientData()
{
    model->select();
}


void PatientView::onBtSearchClicked()
{
    QString keyword = ui->leSearch->text().trimmed();
    qDebug() << "PatientView: Search button clicked with keyword:" << keyword;

    if (keyword.isEmpty()) {
        // 如果搜索框为空，显示所有数据
        model->setFilter("");
    } else {
        // 构建过滤条件：按患者姓名、手机号、ID或身份证号搜索
        QString filter = QString("NAME LIKE '%%1%' OR MOBILEPHONE LIKE '%%1%' OR ID LIKE '%%1%' OR ID_CARD LIKE '%%1%'")
                             .arg(keyword);
        model->setFilter(filter);
    }

    model->select();
}

void PatientView::onBtAddClicked()
{
    qDebug() << "PatientView: Add button clicked";
    emit addPatientRequested();
}

void PatientView::onBtEditClicked()
{
    QModelIndex currentIdx = ui->tableView->currentIndex();
    if (!currentIdx.isValid()) {
        QMessageBox::warning(this, "提示", "请先选中要修改的患者！");
        return;
    }

    // 调试：打印所有列的数据
    qDebug() << "=== Debug Patient Data ===";
    for (int i = 0; i < model->columnCount(); i++) {
        QString header = model->headerData(i, Qt::Horizontal).toString();
        QString value = model->data(model->index(currentIdx.row(), i)).toString();
        qDebug() << "Column" << i << "[" << header << "]:" << value;
    }
    qDebug() << "==========================";

    // 方法1：使用字段名获取（更可靠）
    QSqlRecord record = model->record(currentIdx.row());

    QString idCard = record.value("ID_CARD").toString();
    QString name = record.value("NAME").toString();
    int sex = record.value("SEX").toInt();
    QDate dob = record.value("DOB").toDate();
    double height = record.value("HEIGHT").toDouble();
    double weight = record.value("WEIGHT").toDouble();
    QString mobile = record.value("MOBILEPHONE").toString();

    // 调试输出
    qDebug() << "Extracted data - ID_CARD:" << idCard
             << "NAME:" << name << "SEX:" << sex
             << "DOB:" << dob.toString("yyyy-MM-dd")
             << "HEIGHT:" << height << "WEIGHT:" << weight
             << "MOBILE:" << mobile;

    // 验证身份证号是否有效
    if (idCard.isEmpty() || idCard == "6") {
        qDebug() << "ERROR: Invalid ID card number:" << idCard;
        QMessageBox::warning(this, "错误", "患者身份证号数据异常，无法编辑！");
        return;
    }

    emit editPatientRequested(idCard, name, sex, dob, height, weight, mobile);
}

void PatientView::onBtDeleteClicked()
{
    QModelIndex currentIdx = ui->tableView->currentIndex();
    if (!currentIdx.isValid()) {
        QMessageBox::warning(this, "提示", "请先选中要删除的患者！");
        return;
    }

    QString patId = model->data(model->index(currentIdx.row(), 0)).toString();

    qDebug() << "PatientView: Delete button clicked for id:" << patId;
    emit deletePatientRequested(patId);
}
