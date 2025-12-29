// FaultDao.cpp
#include "FaultDao.h"
#include "DBHelper.h"
#include <QSqlQuery>
#include <QDate>
#include <QVariant>

// 新增故障（SQLite兼容，无需修改绑定逻辑）
bool FaultDao::addFault(const FaultInfo& fault)
{
    QSqlDatabase db = DBHelper::getInstance()->getDatabase();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO fault_info
        (fault_no, vehicle_model_id, fault_type_id, fault_status_id, fault_desc,
         fault_reason, solution, occur_mileage, occur_time, reporter, handler, remark)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");
    // 绑定参数逻辑与MySQL版本完全一致
    query.addBindValue(fault.faultNo);
    query.addBindValue(fault.vehicleModelId);
    query.addBindValue(fault.faultTypeId);
    query.addBindValue(fault.faultStatusId);
    query.addBindValue(fault.faultDesc);
    query.addBindValue(fault.faultReason);
    query.addBindValue(fault.solution);
    query.addBindValue(fault.occurMileage);
    query.addBindValue(fault.occurTime);
    query.addBindValue(fault.reporter);
    query.addBindValue(fault.handler);
    query.addBindValue(fault.remark);

    if (!query.exec()) {
        qDebug() << "新增故障失败：" << query.lastError().text();
        return false;
    }
    return true;
}

bool FaultDao::updateFault(const FaultInfo& fault)
{
    QSqlDatabase db = DBHelper::getInstance()->getDatabase();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query(db);
    query.prepare(R"(
        UPDATE fault_info
        SET vehicle_model_id=?, fault_type_id=?, fault_status_id=?, fault_desc=?,
            fault_reason=?, solution=?, occur_mileage=?, occur_time=?,
            reporter=?, handler=?, remark=?
        WHERE id=?
    )");
    query.addBindValue(fault.vehicleModelId);
    query.addBindValue(fault.faultTypeId);
    query.addBindValue(fault.faultStatusId);
    query.addBindValue(fault.faultDesc);
    query.addBindValue(fault.faultReason);
    query.addBindValue(fault.solution);
    query.addBindValue(fault.occurMileage);
    query.addBindValue(fault.occurTime);
    query.addBindValue(fault.reporter);
    query.addBindValue(fault.handler);
    query.addBindValue(fault.remark);
    query.addBindValue(fault.id);

    if (!query.exec()) {
        qDebug() << "修改故障失败：" << query.lastError().text();
        return false;
    }
    return true;
}

bool FaultDao::deleteFault(qint64 faultId)
{
    QSqlDatabase db = DBHelper::getInstance()->getDatabase();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM fault_info WHERE id=?");
    query.addBindValue(faultId);

    if (!query.exec()) {
        qDebug() << "删除故障失败：" << query.lastError().text();
        return false;
    }
    return true;
}

QList<FaultInfo> FaultDao::queryFault(const QString& modelCode, const QString& statusCode, const QString& typeCode)
{
    QList<FaultInfo> faultList;
       QSqlDatabase db = DBHelper::getInstance()->getDatabase();
       if (!db.isOpen()) {
           qDebug() << "查询故障失败：数据库未连接";
           return faultList;
       }

       // 构建动态SQL（关联查询，兼容空参数筛选）
       QString sql = R"(
           SELECT
               fi.id, fi.fault_no, fi.fault_desc, fi.occur_mileage, fi.occur_time, fi.handler,
               vm.brand || '-' || vm.series AS vehicle_model_name,
               ft.type_name AS fault_type_name,
               fs.status_name AS fault_status_name
           FROM fault_info fi
           LEFT JOIN vehicle_model vm ON fi.vehicle_model_id = vm.id
           LEFT JOIN fault_type ft ON fi.fault_type_id = ft.id
           LEFT JOIN fault_status fs ON fi.fault_status_id = fs.id
           WHERE 1=1
       )";

       QSqlQuery query(db);
       QList<QVariant> params; // 参数列表（防止SQL注入）

       // 动态添加筛选条件（仅当参数非空时）
       if (!modelCode.isEmpty()) {
           sql += " AND vm.model_code = ?";
           params.append(modelCode);
       }
       if (!statusCode.isEmpty()) {
           sql += " AND fs.status_code = ?";
           params.append(statusCode);
       }
       if (!typeCode.isEmpty()) {
           sql += " AND ft.type_code = ?";
           params.append(typeCode);
       }

       // 执行SQL
       query.prepare(sql);
       // 绑定参数
       for (int i = 0; i < params.size(); ++i) {
           query.bindValue(i, params[i]);
       }

       if (!query.exec()) {
           qDebug() << "查询故障失败：" << query.lastError().text() << " SQL：" << sql;
           return faultList;
       }

       // 读取查询结果（关键：判断query.next()返回值）
       while (query.next()) {
           FaultInfo fault;
           fault.id = query.value("id").toLongLong();
           fault.faultNo = query.value("fault_no").toString();
           fault.faultDesc = query.value("fault_desc").toString();
           fault.occurMileage = query.value("occur_mileage").toDouble();
           fault.occurTime = query.value("occur_time").toDateTime();
           fault.handler = query.value("handler").toString();
           fault.vehicleModelName = query.value("vehicle_model_name").toString();
           fault.faultTypeName = query.value("fault_type_name").toString();
           fault.faultStatusName = query.value("fault_status_name").toString();

           faultList.append(fault);
       }

       // 无数据时提示（非错误）
       if (faultList.isEmpty()) {
           qDebug() << "查询故障：无匹配数据，SQL：" << sql << " 参数：" << params;
       }

       return faultList;
}

QString FaultDao::generateFaultNo()
{
    QString dateStr = QDate::currentDate().toString("yyyyMMdd");
    QString prefix = QString("FAULT-%1-").arg(dateStr);

    QSqlDatabase db = DBHelper::getInstance()->getDatabase();
    QSqlQuery query(db);
    query.prepare(QString("SELECT COUNT(*) FROM fault_info WHERE fault_no LIKE ?"));
    query.addBindValue(prefix + "%");
    query.exec();
    query.next();
    int count = query.value(0).toInt() + 1;

    return prefix + QString("%1").arg(count, 3, 10, QChar('0'));
}

