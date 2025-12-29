// FaultDao.h
#ifndef FAULTDAO_H
#define FAULTDAO_H

#include "FaultInfo.h"
#include <QList>
#include <QString>

class FaultDao
{
public:
    // 新增故障
    static bool addFault(const FaultInfo& fault);
    // 修改故障
    static bool updateFault(const FaultInfo& fault);
    // 删除故障
    static bool deleteFault(qint64 faultId);
    // 根据条件查询故障
    static QList<FaultInfo> queryFault(const QString& modelCode = "",
                                       const QString& statusCode = "",
                                       const QString& typeCode = "");
    // 生成故障编号（如FAULT-20250101-001）
    static QString generateFaultNo();

};

#endif // FAULTDAO_H
