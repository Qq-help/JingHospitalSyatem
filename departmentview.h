#ifndef DEPARTMENTVIEW_H
#define DEPARTMENTVIEW_H

#include <QWidget>
#include <QSqlTableModel>

namespace Ui {
class DepartmentView;
}

class DepartmentView : public QWidget
{
    Q_OBJECT

public:
    explicit DepartmentView(QWidget *parent = nullptr);
    ~DepartmentView();

    void loadDepartmentData();

signals:
    void addDepartmentRequested();            // 添加科室请求
    void editDepartmentRequested(const QString &id, const QString &name); // 编辑科室请求
    void deleteDepartmentRequested(const QString &id); // 删除科室请求

private slots:
    void onBtSearchClicked();
    void onBtAddClicked();
    void onBtEditClicked();
    void onBtDeleteClicked();


private:
    Ui::DepartmentView *ui;
    QSqlTableModel *model;
};

#endif // DEPARTMENTVIEW_H
