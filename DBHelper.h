// DBHelper.h
#ifndef DBHELPER_H
#define DBHELPER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QFile>

class DBHelper
{
public:
    static DBHelper* getInstance();
    // 打开SQLite连接（指定数据库文件路径）
    bool openConnection(const QString& dbPath = "./fault_db.sqlite");
    void closeConnection();
    QSqlDatabase getDatabase();

private:
    DBHelper();
    ~DBHelper();
    DBHelper(const DBHelper&) = delete;
    DBHelper& operator=(const DBHelper&) = delete;

    // 初始化数据库表结构（首次运行时创建）
    bool initDatabaseSchema();

    static DBHelper* m_instance;
    QSqlDatabase m_db;
};

#endif // DBHELPER_H
