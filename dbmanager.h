#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

// 单例模式：全局唯一数据库管理类
class DBManager {
public:
    // 外部获取唯一实例的接口
    static DBManager* getInstance();
    // 获取数据库连接（供其他模块操作数据库）
    QSqlDatabase getDatabase();
    // 关闭数据库连接（程序退出时调用）
    void closeDatabase();
    // 验证数据库连接状态
    bool isConnected();

private:
    // 私有构造函数（禁止外部创建实例）
    DBManager();
    // 禁止拷贝和赋值（避免多实例）
    DBManager(const DBManager&) = delete;
    DBManager& operator=(const DBManager&) = delete;
    // 私有析构函数
    ~DBManager();

    static DBManager* instance;  // 唯一实例指针
    QSqlDatabase db;             // 数据库连接对象
    QString dbPath;               // 数据库文件路径（SQLite）
};

#endif // DBMANAGER_H
