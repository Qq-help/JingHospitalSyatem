#ifndef PATIENTEDITVIEW_H
#define PATIENTEDITVIEW_H

#include <QWidget>
#include <QMessageBox>
#include <QDate>
#include "dbmanager.h"

namespace Ui {
class PatientEditView;
}

class PatientEditView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientEditView(QWidget *parent = nullptr);
    ~PatientEditView();

    // 修改：移除id参数，只传身份证号和其他信息
    void setPatientData(const QString &idCard, const QString &name, int sex,
                        QDate dob, double height, double weight, const QString &mobile);

    // 新增：获取原始身份证号（用于编辑时的唯一性检查）
    QString getOriginalIdCard() const { return m_originalIdCard; }

signals:
    // 修改：移除id参数，身份证号放在第二个位置
    void saveRequested(const QString &name, const QString &idCard, int sex,
                       QDate dob, double height, double weight, const QString &mobile, bool isAddMode);
    void cancelRequested();
    void dataSaved();

private slots:
    void onBtSaveClicked();
    void onBtCancelClicked();

private:
    Ui::PatientEditView *ui;
    QString m_originalIdCard;  // 保存原始身份证号
    bool m_isAddMode;
};

#endif // PATIENTEDITVIEW_H
