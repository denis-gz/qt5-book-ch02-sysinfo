#pragma once

#include "SysInfo.h"

#include <QtGlobal>
#include <QVector>

class SysInfoLinuxImpl: public SysInfo
{
public:
    SysInfoLinuxImpl();

    void init() override;
    double cpuLoadAverage() override;
    double memoryUsed() override;

private:
    QVector<quint64> cpuRawData();

    QVector<quint64> mCpuLoadLastValues;
};

