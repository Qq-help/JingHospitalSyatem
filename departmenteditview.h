#ifndef DEPARTMENTEDITVIEW_H
#define DEPARTMENTEDITVIEW_H

#include <QWidget>
#include <QString>

namespace Ui {
class DepartmentEditView;
}

class DepartmentEditView : public QWidget
{
    Q_OBJECT

public:
    explicit DepartmentEditView(QWidget *parent = nullptr);
    ~DepartmentEditView();

    // 设置科室数据
    void setDeptData(const QString &id, const QString &name);

signals:
    void saveRequested(const QString &id, const QString &name, bool isAddMode);  // 保存请求信号
    void cancelRequested();  // 取消请求信号
    void dataSaved();        // 数据保存成功信号（保留给刷新用）

private slots:
    void onBtSaveClicked();
    void onBtCancelClicked();

private:
    Ui::DepartmentEditView *ui;
    QString m_deptId;
    bool m_isAddMode;
};

#endif // DEPARTMENTEDITVIEW_H
