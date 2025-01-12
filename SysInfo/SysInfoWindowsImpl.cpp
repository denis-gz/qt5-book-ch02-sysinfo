#include "SysInfoWindowsImpl.h"
#include "qglobal.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

SysInfoWindowsImpl::SysInfoWindowsImpl()
    : SysInfo()
{ }

void SysInfoWindowsImpl::init()
{
    mCpuLoadLastValues = cpuRawData();
}

double SysInfoWindowsImpl::cpuLoadAverage()
{
    QVector<quint64> firstSample = mCpuLoadLastValues;
    QVector<quint64> secondSample = cpuRawData();
    mCpuLoadLastValues = secondSample;

    quint64 currentIdle = secondSample[0] - firstSample[0];
    quint64 currentKernel = secondSample[1] - firstSample[1];
    quint64 currentUser = secondSample[2] - firstSample[2];
    quint64 currentSystem = currentKernel + currentUser;
    if (!currentSystem)
        return mLastCpuUsage;

    double percent = (currentSystem - currentIdle) * 100.0 / currentSystem ;
    mLastCpuUsage = qBound(0.0, percent, 100.0);
    return mLastCpuUsage;
}

double SysInfoWindowsImpl::memoryUsed()
{
    MEMORYSTATUSEX memoryStatus;
    memoryStatus.dwLength = sizeof(MEMORYSTATUSEX);
    if (GlobalMemoryStatusEx(&memoryStatus)) {
        qulonglong memoryPhysicalUsed = memoryStatus.ullTotalPhys - memoryStatus.ullAvailPhys;
        return (double)memoryPhysicalUsed / (double) memoryStatus.ullTotalPhys * 100.0;
    }
    else
        return NAN;
}

QVector<quint64> SysInfoWindowsImpl::cpuRawData()
{
    QVector<quint64> rawData;

    FILETIME idleTime;
    FILETIME kernelTime;
    FILETIME userTime;
    if (GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
        rawData.append(convertFileTime(idleTime));
        rawData.append(convertFileTime(kernelTime));
        rawData.append(convertFileTime(userTime));
    }
    return rawData;
}

quint64 SysInfoWindowsImpl::convertFileTime(const FILETIME &filetime) const
{
    ULARGE_INTEGER largeInteger;
    largeInteger.LowPart = filetime.dwLowDateTime;
    largeInteger.HighPart = filetime.dwHighDateTime;
    return largeInteger.QuadPart;
}
