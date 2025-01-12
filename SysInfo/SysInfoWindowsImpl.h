#include "SysInfo.h"

#include <QtGlobal>
#include <QVector>

typedef struct _FILETIME FILETIME;

class SysInfoWindowsImpl: public SysInfo
{
public:
    SysInfoWindowsImpl();

    void init() override;
    double cpuLoadAverage() override;
    double memoryUsed() override;

private:
    QVector<quint64> cpuRawData();
    quint64 convertFileTime(const FILETIME& filetime) const;

    quint64 mLastCpuUsage = 0;
    QVector<quint64> mCpuLoadLastValues;
};
