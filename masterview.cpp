#include "masterview.h"
#include "ui_masterview.h"

// 添加所有需要的头文件包含
#include "loginview.h"
#include "welcomeview.h"
#include "departmentview.h"
#include "departmenteditview.h"
#include "doctorview.h"
#include "doctoreditview.h"
#include "patientview.h"
#include "patienteditview.h"
#include "dbmanager.h"
#include <QDebug>
#include <QSqlQuery>
#include <QMessageBox>
#include <QVariant>  // 添加这个头文件

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);
    DBManager::getInstance();

    // 初始化页面
    loginView = new LoginView(this);
    welcomeView = new WelcomeView(this);
    departmentView = new DepartmentView(this);
    departmentEditView = new DepartmentEditView(this);
    doctorView = new DoctorView(this);
    doctorEditView = new DoctorEditView(this);
    patientView = new PatientView(this);
    patientEditView = new PatientEditView(this);

    // 添加到stackedWidget
    ui->stackedWidget->addWidget(loginView);
    ui->stackedWidget->addWidget(welcomeView);
    ui->stackedWidget->addWidget(departmentView);
    ui->stackedWidget->addWidget(departmentEditView);
    ui->stackedWidget->addWidget(doctorView);
    ui->stackedWidget->addWidget(doctorEditView);
    ui->stackedWidget->addWidget(patientView);
    ui->stackedWidget->addWidget(patientEditView);
    ui->stackedWidget->setCurrentWidget(loginView);

    // ========== 连接所有页面信号 ==========

    // 1. 登录页面信号
    connect(loginView, &LoginView::loginRequested, this, [=]() {
        qDebug() << "MasterView: Received loginRequested signal";
        goWelcomeView();
    });

    // 2. 欢迎页面信号
    connect(welcomeView, &WelcomeView::patientManageRequested, this, [=]() {
        qDebug() << "MasterView: Received patientManageRequested signal";
        goPatientView();
    });

    connect(welcomeView, &WelcomeView::departmentManageRequested, this, [=]() {
        qDebug() << "MasterView: Received departmentManageRequested signal";
        goDepartmentView();
    });

    connect(welcomeView, &WelcomeView::doctorManageRequested, this, [=]() {
        qDebug() << "MasterView: Received doctorManageRequested signal";
        goDoctorView();
    });

    // 3. 科室管理页面信号
    connect(departmentView, &DepartmentView::addDepartmentRequested, this, [=]() {
        qDebug() << "MasterView: Received addDepartmentRequested";
        // 清空编辑数据（新增模式）
        departmentEditView->setDeptData("", "");
        goDepartmentEditView();
    });

    connect(departmentView, &DepartmentView::editDepartmentRequested, this, [=](const QString &id, const QString &name) {
        qDebug() << "MasterView: Received editDepartmentRequested for id:" << id;
        // 设置编辑数据
        departmentEditView->setDeptData(id, name);
        goDepartmentEditView();
    });

    connect(departmentView, &DepartmentView::deleteDepartmentRequested, this, [=](const QString &id) {
        qDebug() << "MasterView: Received deleteDepartmentRequested for id:" << id;

        // 检查科室下是否有医生
        QSqlQuery query(DBManager::getInstance()->getDatabase());
        query.prepare("SELECT COUNT(*) FROM Doctor WHERE DEPARTMENT_ID = ?");
        query.addBindValue(id);
        if (query.exec() && query.next()) {
            if (query.value(0).toInt() > 0) {
                QMessageBox::critical(this, "删除失败", "该科室下有医生，无法删除！");
                return;
            }
        }

        // 确认删除
        if (QMessageBox::question(this, "确认删除",
                                  "确定要删除该科室吗？",
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No) != QMessageBox::Yes) {
            return;
        }

        // 执行删除
        query.prepare("DELETE FROM Department WHERE ID = ?");
        query.addBindValue(id);
        if (query.exec()) {
            QMessageBox::information(this, "成功", "科室删除成功！");
            // 刷新科室列表
            departmentView->loadDepartmentData();
        } else {
            QMessageBox::critical(this, "失败", "删除失败：" + query.lastError().text());
        }
    });

    // 4. 科室编辑页面信号
    connect(departmentEditView, &DepartmentEditView::saveRequested, this, [=](const QString &deptId, const QString &deptName, bool isAddMode) {
        qDebug() << "MasterView: Received saveRequested for department";

        QSqlQuery query(DBManager::getInstance()->getDatabase());
        if (isAddMode) {
            query.prepare("INSERT INTO Department (ID, NAME) VALUES (?, ?)");
            query.addBindValue(deptId);
            query.addBindValue(deptName);
        } else {
            query.prepare("UPDATE Department SET NAME = ? WHERE ID = ?");
            query.addBindValue(deptName);
            query.addBindValue(deptId);
        }

        if (query.exec()) {
            QMessageBox::information(this, "成功", isAddMode ? "新增成功" : "修改成功");
            // 发射数据保存信号，让列表刷新
            emit departmentEditView->dataSaved();
            // 返回科室列表
            goDepartmentView();
        } else {
            QMessageBox::critical(this, "失败", query.lastError().text());
        }
    });

    connect(departmentEditView, &DepartmentEditView::cancelRequested, this, [=]() {
        qDebug() << "MasterView: Received cancelRequested from DepartmentEditView";
        goDepartmentView();
    });

    // 连接数据保存信号，刷新科室列表
    connect(departmentEditView, &DepartmentEditView::dataSaved, departmentView, &DepartmentView::loadDepartmentData);

    // 5. 医生管理页面信号
    connect(doctorView, &DoctorView::addDoctorRequested, this, [=]() {
        qDebug() << "MasterView: Received addDoctorRequested";
        // 清空编辑数据（新增模式）- 传递3个参数
        doctorEditView->setDoctorData("", "", "");
        goDoctorEditView();
    });

    connect(doctorView, &DoctorView::editDoctorRequested, this, [=](const QString &id, const QString &name, const QString &empNo, const QString &deptId) {
        qDebug() << "MasterView: 编辑医生 - 原工号:" << empNo << "原科室ID:" << deptId;
        doctorEditView->setDoctorData(empNo, name, deptId);
        goDoctorEditView();
    });

    connect(doctorView, &DoctorView::deleteDoctorRequested, this, [=](const QString &id) {
        qDebug() << "MasterView: Received deleteDoctorRequested for id:" << id;

        // 检查医生是否有诊疗记录
        QSqlQuery query(DBManager::getInstance()->getDatabase());
        query.prepare("SELECT COUNT(*) FROM History WHERE DOCTOR_ID = ?");
        query.addBindValue(id);
        if (query.exec() && query.next()) {
            if (query.value(0).toInt() > 0) {
                QMessageBox::critical(this, "删除失败", "该医生有诊疗记录，无法删除！");
                return;
            }
        }

        // 确认删除
        if (QMessageBox::question(this, "确认删除",
                                  "确定要删除该医生吗？",
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No) != QMessageBox::Yes) {
            return;
        }

        // 执行删除
        query.prepare("DELETE FROM Doctor WHERE ID = ?");
        query.addBindValue(id);
        if (query.exec()) {
            QMessageBox::information(this, "成功", "医生删除成功！");
            // 刷新医生列表
            doctorView->loadDoctorData();
        } else {
            QMessageBox::critical(this, "失败", "删除失败：" + query.lastError().text());
        }
    });

    // 6. 医生编辑页面信号
    connect(doctorEditView, &DoctorEditView::saveRequested, this, [=](const QString &name, const QString &empNo, const QString &deptId, bool isAddMode) {
        if (empNo.isEmpty() || name.isEmpty()) {
            QMessageBox::warning(this, "提示", "工号和姓名不能为空！");
            return;
        }

        QSqlQuery query(DBManager::getInstance()->getDatabase());

        if (isAddMode) {
            query.prepare("INSERT INTO Doctor (EMPLOYEE_NO, NAME, DEPARTMENT_ID) VALUES (?, ?, ?)");
            query.addBindValue(empNo);
            query.addBindValue(name);
            query.addBindValue(deptId.isEmpty() ? QVariant() : deptId);
        } else {
            // 关键：根据原始工号更新
            query.prepare("UPDATE Doctor SET EMPLOYEE_NO = ?, NAME = ?, DEPARTMENT_ID = ? WHERE EMPLOYEE_NO = ?");
            query.addBindValue(empNo);
            query.addBindValue(name);
            query.addBindValue(deptId.isEmpty() ? QVariant() : deptId);
            query.addBindValue(doctorEditView->getOriginalEmpNo());

            qDebug() << "更新医生: 新工号" << empNo << "新科室" << deptId
                     << "原始工号" << doctorEditView->getOriginalEmpNo();
        }

        if (query.exec()) {
            QMessageBox::information(this, "成功", isAddMode ? "医生新增成功！" : "医生修改成功！");
            emit doctorEditView->dataSaved();
            goDoctorView();
        } else {
            qDebug() << "更新失败:" << query.lastError().text();
            QMessageBox::critical(this, "失败", "保存失败：" + query.lastError().text());
        }
    });

    connect(doctorEditView, &DoctorEditView::cancelRequested, this, [=]() {
        qDebug() << "MasterView: Received cancelRequested from DoctorEditView";
        goDoctorView();
    });

    // 连接数据保存信号，刷新医生列表
    connect(doctorEditView, &DoctorEditView::dataSaved, doctorView, &DoctorView::loadDoctorData);



    // 7. 患者管理页面信号
    connect(patientView, &PatientView::addPatientRequested, this, [=]() {
        qDebug() << "MasterView: Received addPatientRequested";
        // 清空编辑数据（新增模式）- 传递7个参数
        patientEditView->setPatientData("", "", 0, QDate::currentDate(), 0.0, 0.0, "");
        goPatientEditView();
    });

    // 需要修改 PatientView 的信号，现在应该只传递7个参数
    connect(patientView, &PatientView::editPatientRequested, this, [=](const QString &idCard, const QString &name, int sex,
                                                                       QDate dob, double height, double weight, const QString &mobile) {
        qDebug() << "MasterView: Received editPatientRequested for idCard:" << idCard;
        // 设置编辑数据 - 传递7个参数
        patientEditView->setPatientData(idCard, name, sex, dob, height, weight, mobile);
        goPatientEditView();
    });

    connect(patientView, &PatientView::deletePatientRequested, this, [=](const QString &id) {
        qDebug() << "MasterView: Received deletePatientRequested for id:" << id;

        // 检查患者是否有诊疗记录
        QSqlQuery query(DBManager::getInstance()->getDatabase());
        query.prepare("SELECT COUNT(*) FROM History WHERE PATIENT_ID = ?");
        query.addBindValue(id);
        if (query.exec() && query.next()) {
            if (query.value(0).toInt() > 0) {
                QMessageBox::critical(this, "删除失败", "该患者有诊疗记录，无法删除！");
                return;
            }
        }

        // 确认删除
        if (QMessageBox::question(this, "确认删除",
                                  "确定要删除该患者吗？",
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No) != QMessageBox::Yes) {
            return;
        }

        // 执行删除
        query.prepare("DELETE FROM Patient WHERE ID = ?");
        query.addBindValue(id);
        if (query.exec()) {
            QMessageBox::information(this, "成功", "患者删除成功！");
            // 刷新患者列表
            patientView->loadPatientData();
        } else {
            QMessageBox::critical(this, "失败", "删除失败：" + query.lastError().text());
        }
    });

    // 8. 患者编辑页面信号
    connect(patientEditView, &PatientEditView::saveRequested, this, [=](const QString &name, const QString &idCard, int sex,
                                                                        QDate dob, double height, double weight, const QString &mobile, bool isAddMode) {
        qDebug() << "MasterView: Received saveRequested for patient";

        // 1. 基本验证
        if (idCard.isEmpty()) {
            QMessageBox::warning(this, "提示", "身份证号不能为空！");
            return;
        }

        if (name.isEmpty()) {
            QMessageBox::warning(this, "提示", "患者姓名不能为空！");
            return;
        }

        // 2. 验证身份证号格式（更灵活的验证）
        QString cleanedIdCard = idCard.trimmed();
        if (cleanedIdCard.length() != 15 && cleanedIdCard.length() != 18) {
            QMessageBox::warning(this, "提示", QString("身份证号长度不正确！应为15位或18位，当前为%1位").arg(cleanedIdCard.length()));
            return;
        }

        // 检查是否为纯数字（15位）或17位数字+最后一位数字/X（18位）
        bool idCardValid = true;
        if (cleanedIdCard.length() == 15) {
            // 15位身份证：全部为数字
            QRegularExpression re("^\\d{15}$");
            idCardValid = re.match(cleanedIdCard).hasMatch();
        } else if (cleanedIdCard.length() == 18) {
            // 18位身份证：前17位为数字，最后一位为数字或X
            QRegularExpression re("^\\d{17}[\\dXx]$");
            idCardValid = re.match(cleanedIdCard).hasMatch();
        }

        if (!idCardValid) {
            QMessageBox::warning(this, "提示", "身份证号格式不正确！");
            return;
        }

        // 3. 检查身份证号唯一性
        QSqlQuery uniqueQuery(DBManager::getInstance()->getDatabase());
        if (isAddMode) {
            // 新增：检查身份证号是否已存在
            uniqueQuery.prepare("SELECT COUNT(*) FROM Patient WHERE ID_CARD = ?");
            uniqueQuery.addBindValue(cleanedIdCard);
        } else {
            // 编辑：检查身份证号是否被其他患者使用
            uniqueQuery.prepare("SELECT COUNT(*) FROM Patient WHERE ID_CARD = ? AND ID_CARD != ?");
            uniqueQuery.addBindValue(cleanedIdCard);
            uniqueQuery.addBindValue(patientEditView->getOriginalIdCard());
        }

        if (uniqueQuery.exec() && uniqueQuery.next()) {
            if (uniqueQuery.value(0).toInt() > 0) {
                QMessageBox::warning(this, "提示", "该身份证号已存在！");
                return;
            }
        }

        // 4. 计算年龄
        int age = QDate::currentDate().year() - dob.year();
        if (dob > QDate::currentDate()) {
            QMessageBox::warning(this, "提示", "出生日期不能晚于今天！");
            return;
        }

        // 5. 执行保存
        QSqlQuery query(DBManager::getInstance()->getDatabase());
        bool success = false;

        if (isAddMode) {
            // 新增患者
            query.prepare("INSERT INTO Patient (ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
                          "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
            query.addBindValue(cleanedIdCard);
            query.addBindValue(name);
            query.addBindValue(sex);
            query.addBindValue(dob.toString("yyyy-MM-dd"));
            query.addBindValue(height);
            query.addBindValue(weight);
            query.addBindValue(mobile);
            query.addBindValue(age);
            success = query.exec();
        } else {
            // 编辑患者
            query.prepare("UPDATE Patient SET ID_CARD = ?, NAME = ?, SEX = ?, DOB = ?, "
                          "HEIGHT = ?, WEIGHT = ?, MOBILEPHONE = ?, AGE = ? WHERE ID_CARD = ?");
            query.addBindValue(cleanedIdCard);
            query.addBindValue(name);
            query.addBindValue(sex);
            query.addBindValue(dob.toString("yyyy-MM-dd"));
            query.addBindValue(height);
            query.addBindValue(weight);
            query.addBindValue(mobile);
            query.addBindValue(age);
            query.addBindValue(patientEditView->getOriginalIdCard());
            success = query.exec();
        }

        if (success) {
            QMessageBox::information(this, "成功", isAddMode ? "患者新增成功！" : "患者修改成功！");
            emit patientEditView->dataSaved();
            goPatientView();
        } else {
            QString error = query.lastError().text();
            qDebug() << "Save patient error:" << error;
            QMessageBox::critical(this, "失败", QString("%1失败：%2").arg(isAddMode ? "新增" : "修改").arg(error));
        }
    });

    // 连接数据保存信号，刷新患者列表
    connect(patientEditView, &PatientEditView::dataSaved, patientView, &PatientView::loadPatientData);

    // ========== 连接主窗口按钮 ==========

    // 9. 主窗口的返回按钮
    connect(ui->btBack, &QPushButton::clicked, this, [=]() {
        qDebug() << "MasterView: Back button clicked";
        // 根据当前页面决定返回到哪个页面
        QWidget *current = ui->stackedWidget->currentWidget();

        if (current == departmentView ||
            current == doctorView ||
            current == patientView) {
            goWelcomeView();
        } else if (current == departmentEditView) {
            goDepartmentView();
        } else if (current == doctorEditView) {
            goDoctorView();
        } else if (current == patientEditView) {
            goPatientView();
        } else if (current == welcomeView) {
            // 如果在欢迎页面点击返回，则返回到登录页面
            goLoginView();
        }
    });

    // 10. 主窗口的退出登录按钮
    connect(ui->btLogout, &QPushButton::clicked, this, [=]() {
        qDebug() << "MasterView: Logout button clicked from toolbar";
        goLoginView();
    });

    // 初始状态：在登录页面隐藏返回和退出按钮
    ui->btBack->setVisible(false);
    ui->btLogout->setVisible(false);
}

MasterView::~MasterView()
{
    delete ui;
}

// ========== 页面跳转函数 ==========
void MasterView::goLoginView()
{
    qDebug() << "MasterView: Switching to login view";
    ui->stackedWidget->setCurrentWidget(loginView);
    ui->btBack->setVisible(false);
    ui->btLogout->setVisible(false);
    ui->labelTitle->setText("用户登录");
}

void MasterView::goWelcomeView()
{
    qDebug() << "MasterView: Switching to welcome view";
    ui->stackedWidget->setCurrentWidget(welcomeView);
    ui->btBack->setVisible(true);
    ui->btLogout->setVisible(true);
    ui->btBack->setText("返回");
    ui->labelTitle->setText("医院诊疗系统");
}

void MasterView::goDepartmentView()
{
    qDebug() << "MasterView: Switching to department view";
    ui->stackedWidget->setCurrentWidget(departmentView);
    ui->labelTitle->setText("科室管理");
}

void MasterView::goDepartmentEditView()
{
    qDebug() << "MasterView: Switching to department edit view";
    ui->stackedWidget->setCurrentWidget(departmentEditView);
    ui->labelTitle->setText("科室编辑");
}

void MasterView::goDoctorView()
{
    qDebug() << "MasterView: Switching to doctor view";
    ui->stackedWidget->setCurrentWidget(doctorView);
    ui->labelTitle->setText("医生管理");
}

void MasterView::goDoctorEditView()
{
    qDebug() << "MasterView: Switching to doctor edit view";
    ui->stackedWidget->setCurrentWidget(doctorEditView);
    ui->labelTitle->setText("医生编辑");
}

void MasterView::goPatientView()
{
    qDebug() << "MasterView: Switching to patient view";
    ui->stackedWidget->setCurrentWidget(patientView);
    ui->labelTitle->setText("患者管理");
}

void MasterView::goPatientEditView()
{
    qDebug() << "MasterView: Switching to patient edit view";
    ui->stackedWidget->setCurrentWidget(patientEditView);
    ui->labelTitle->setText("患者编辑");
}

// ========== 数据设置函数 ==========
void MasterView::setDepartmentEditData(const QString &id, const QString &name)
{
    departmentEditView->setDeptData(id, name);
}

void MasterView::setDoctorEditData(const QString &empNo, const QString &name, const QString &deptId)
{
    // 现在只需要3个参数
    doctorEditView->setDoctorData(empNo, name, deptId);
}

void MasterView::setPatientEditData(const QString &idCard, const QString &name, int sex,
                                    const QDate &dob, double height, double weight, const QString &mobile)
{
    // 传递7个参数给PatientEditView
    patientEditView->setPatientData(idCard, name, sex, dob, height, weight, mobile);
}
