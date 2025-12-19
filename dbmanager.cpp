#include "dbmanager.h"
#include <QSqlQuery>
#include <QDebug>


DBManager* DBManager::instance = nullptr;

DBManager::DBManager() {
    // ******** 替换为你复制的绝对路径（双反斜杠） ********
    dbPath = "HospitalDB.db";
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);

    if (db.open()) {
        qDebug() << "✅ 数据库连接成功！";

        // 仅验证表是否存在（无修改操作）
        QStringList tables = db.tables();
        qDebug() << "📋 数据库中所有表：" << tables;

        // 验证核心表是否存在
        bool hasDept = tables.contains("Department", Qt::CaseInsensitive);
        bool hasDoctor = tables.contains("Doctor", Qt::CaseInsensitive);
        bool hasPatient = tables.contains("Patient", Qt::CaseInsensitive);
        qDebug() << "🔍 科室表存在：" << hasDept;
        qDebug() << "🔍 医生表存在：" << hasDoctor;
        qDebug() << "🔍 患者表存在：" << hasPatient;
    } else {
        qDebug() << "❌ 数据库连接失败：" << db.lastError().text();
    }
}

DBManager* DBManager::getInstance() {
    if (!instance) {
        instance = new DBManager();
    }
    return instance;
}

QSqlDatabase DBManager::getDatabase() {
    return db;
}

DBManager::~DBManager() {
    db.close();
}
