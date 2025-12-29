// FaultInfo.h
#ifndef FAULTINFO_H
#define FAULTINFO_H

#include <QDateTime>
#include <QString>

struct FaultInfo
{
    qint64 id = 0;                  // 故障ID
    QString faultNo;                // 故障编号
    int vehicleModelId = 0;         // 车型ID
    int faultTypeId = 0;            // 故障类型ID
    int faultStatusId = 0;          // 故障状态ID
    QString faultDesc;              // 故障描述
    QString faultReason;            // 故障原因
    QString solution;               // 解决方案
    double occurMileage = 0.0;      // 发生里程
    QDateTime occurTime;            // 发生时间
    QString reporter;               // 上报人
    QString handler;                // 处理人
    QString remark;                 // 备注
    QDateTime createTime;           // 创建时间
    QDateTime updateTime;           // 更新时间

    // 关联字段（用于显示）
    QString vehicleModelName;       // 车型名称（品牌+车系）
    QString faultTypeName;          // 故障类型名称
    QString faultStatusName;        // 故障状态名称
};

#endif // FAULTINFO_H
