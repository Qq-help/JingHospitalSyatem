#include "doctorview.h"
#include "ui_doctorview.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlRecord>
#include "dbmanager.h"
#include <QDebug>

DoctorView::DoctorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DoctorView)
{
    ui->setupUi(this);

    // 初始化数据模型
    model = new QSqlTableModel(this);
    model->setTable("Doctor");

    // 设置要显示的列和顺序
    model->setHeaderData(model->fieldIndex("ID"), Qt::Horizontal, "医生ID");
    model->setHeaderData(model->fieldIndex("EMPLOYEE_NO"), Qt::Horizontal, "工号");
    model->setHeaderData(model->fieldIndex("NAME"), Qt::Horizontal, "医生姓名");
    model->setHeaderData(model->fieldIndex("DEPARTMENT_ID"), Qt::Horizontal, "所属科室ID");

    model->select();

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 隐藏ID列
    int idCol = model->fieldIndex("ID");
    if (idCol >= 0) {
        ui->tableView->hideColumn(idCol);
    }

    // 修正：隐藏创建时间列
    int createdCol = model->fieldIndex("CREATED_TIME");
    if (createdCol >= 0) {
        ui->tableView->hideColumn(createdCol);
    }

    // 调整列宽
    ui->tableView->setColumnWidth(model->fieldIndex("EMPLOYEE_NO"), 80);
    ui->tableView->setColumnWidth(model->fieldIndex("NAME"), 120);
    ui->tableView->setColumnWidth(model->fieldIndex("DEPARTMENT_ID"), 100);

    // 连接按钮到槽函数
    connect(ui->btAdd, &QPushButton::clicked, this, &DoctorView::onBtAddClicked);
    connect(ui->btEdit, &QPushButton::clicked, this, &DoctorView::onBtEditClicked);
    connect(ui->btDelete, &QPushButton::clicked, this, &DoctorView::onBtDeleteClicked);
    connect(ui->btSearch, &QPushButton::clicked, this, &DoctorView::onBtSearchClicked);
    connect(ui->leSearch, &QLineEdit::returnPressed, this, &DoctorView::onBtSearchClicked);
}

DoctorView::~DoctorView()
{
    delete model;
    delete ui;
}

void DoctorView::loadDoctorData()
{
    model->select();
}

void DoctorView::onBtSearchClicked()
{
    QString keyword = ui->leSearch->text().trimmed();
    qDebug() << "DoctorView: Search button clicked with keyword:" << keyword;

    if (keyword.isEmpty()) {
        // 如果搜索框为空，显示所有数据
        model->setFilter("");
    } else {
        // 构建过滤条件：按医生姓名、工号或ID搜索
        QString filter = QString("NAME LIKE '%%1%' OR EMPLOYEE_NO LIKE '%%1%' OR ID LIKE '%%1%' OR DEPARTMENT_ID LIKE '%%1%'")
                             .arg(keyword);
        model->setFilter(filter);
    }

    model->select();
}

void DoctorView::onBtAddClicked()
{
    qDebug() << "DoctorView: Add button clicked";
    emit addDoctorRequested();
}

void DoctorView::onBtEditClicked()
{
    QModelIndex currentIdx = ui->tableView->currentIndex();
    if (!currentIdx.isValid()) {
        QMessageBox::warning(this, "提示", "请先选中要删除的医生！");
        return;
    }

    QSqlRecord record = model->record(currentIdx.row());
    QString id = record.value("ID").toString();
    QString name = record.value("NAME").toString();
    QString empNo = record.value("EMPLOYEE_NO").toString();
    QString deptId = record.value("DEPARTMENT_ID").toString();

    qDebug() << "编辑医生 - ID:" << id << "姓名:" << name << "工号:" << empNo << "科室ID:" << deptId;
    emit editDoctorRequested(id, name, empNo, deptId);
}

void DoctorView::onBtDeleteClicked()
{
    QModelIndex currentIdx = ui->tableView->currentIndex();
    if (!currentIdx.isValid()) {
        QMessageBox::warning(this, "提示", "请先选中要删除的医生！");
        return;
    }

    // 获取医生ID（第一列）
    QString docId = model->data(model->index(currentIdx.row(), 0)).toString();

    qDebug() << "DoctorView: Delete button clicked for id:" << docId;
    emit deleteDoctorRequested(docId);
}
