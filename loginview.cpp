#include "loginview.h"
#include "ui_loginview.h"
#include "dbmanager.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QDebug>
#include <QDateTime>  // 添加这个头文件

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);

    ui->lePassword->setEchoMode(QLineEdit::Password);

    connect(ui->btSignIn, &QPushButton::clicked, this, &LoginView::onBtSignInClicked);
    connect(ui->lePassword, &QLineEdit::returnPressed, this, &LoginView::onBtSignInClicked);
    connect(ui->leUsername, &QLineEdit::returnPressed, this, &LoginView::onBtSignInClicked);
}

LoginView::~LoginView()
{
    delete ui;
}

void LoginView::onBtSignInClicked()
{
    QString username = ui->leUsername->text().trimmed();
    QString password = ui->lePassword->text().trimmed();

    if (username.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名不能为空！");
        ui->leUsername->setFocus();
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(this, "提示", "密码不能为空！");
        ui->lePassword->setFocus();
        return;
    }

    QSqlQuery query(DBManager::getInstance()->getDatabase());
    query.prepare("SELECT ID, FULLNAME FROM User WHERE USERNAME = ? AND PASSWORD = ?");
    query.addBindValue(username);
    query.addBindValue(password);

    if (query.exec() && query.next()) {
        QString userId = query.value(0).toString();
        QString fullname = query.value(1).toString();

        QSqlQuery historyQuery(DBManager::getInstance()->getDatabase());
        historyQuery.prepare("INSERT INTO History (USER_ID, EVENT, TIMESTAMP) VALUES (?, ?, ?)");
        historyQuery.addBindValue(userId);
        historyQuery.addBindValue(QString("用户【%1】登录系统").arg(username));
        historyQuery.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        historyQuery.exec();

        qDebug() << "登录成功，用户：" << fullname;
        emit loginRequested(username, password);
    } else {
        QMessageBox::warning(this, "登录失败", "用户名或密码错误！");
        ui->lePassword->clear();
        ui->lePassword->setFocus();
    }
}
