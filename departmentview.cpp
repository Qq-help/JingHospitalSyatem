#include "departmentview.h"
#include "ui_departmentview.h"
#include <QMessageBox>
#include <QSqlQuery>
#include "dbmanager.h"
#include <QDebug>

DepartmentView::DepartmentView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepartmentView)
{
    ui->setupUi(this);

    // 初始化数据模型
    model = new QSqlTableModel(this);
    model->setTable("Department");
    model->select();
    model->setHeaderData(0, Qt::Horizontal, "科室ID");
    model->setHeaderData(1, Qt::Horizontal, "科室名称");
    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 连接按钮到槽函数
    connect(ui->btSearch, &QPushButton::clicked, this, &DepartmentView::onBtSearchClicked);
    connect(ui->btAdd, &QPushButton::clicked, this, &DepartmentView::onBtAddClicked);
    connect(ui->btEdit, &QPushButton::clicked, this, &DepartmentView::onBtEditClicked);
    connect(ui->btDelete, &QPushButton::clicked, this, &DepartmentView::onBtDeleteClicked);
     connect(ui->leSearch, &QLineEdit::returnPressed, this, &DepartmentView::onBtSearchClicked);
}

DepartmentView::~DepartmentView()
{
    delete model;
    delete ui;
}

void DepartmentView::loadDepartmentData()
{
    model->select();
}


void DepartmentView::onBtSearchClicked()
{
    QString keyword = ui->leSearch->text().trimmed();
    if (keyword.isEmpty()) {
        model->setFilter("");
    } else {
        // 按科室ID或名称查找
        QString filter = QString("ID LIKE '%%1%' OR NAME LIKE '%%1%'").arg(keyword);
        model->setFilter(filter);
    }
    model->select();
}

void DepartmentView::onBtAddClicked()
{
    qDebug() << "DepartmentView: Add button clicked";
    emit addDepartmentRequested();
}

void DepartmentView::onBtEditClicked()
{
    QModelIndex currentIdx = ui->tableView->currentIndex();
    if (!currentIdx.isValid()) {
        QMessageBox::warning(this, "提示", "请先选中要修改的科室！");
        return;
    }

    QString deptId = model->data(model->index(currentIdx.row(), 0)).toString();
    QString deptName = model->data(model->index(currentIdx.row(), 1)).toString();

    qDebug() << "DepartmentView: Edit button clicked for id:" << deptId;
    emit editDepartmentRequested(deptId, deptName);
}

void DepartmentView::onBtDeleteClicked()
{
    QModelIndex currentIdx = ui->tableView->currentIndex();
    if (!currentIdx.isValid()) {
        QMessageBox::warning(this, "提示", "请先选中要删除的科室！");
        return;
    }

    QString deptId = model->data(model->index(currentIdx.row(), 0)).toString();

    qDebug() << "DepartmentView: Delete button clicked for id:" << deptId;
    emit deleteDepartmentRequested(deptId);
}
