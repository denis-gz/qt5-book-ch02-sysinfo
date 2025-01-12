#pragma once

class SysInfo
{
    SysInfo(const SysInfo&) = delete;
    SysInfo& operator=(const SysInfo& rhs) = delete;

public:
    static SysInfo& instance();
    virtual ~SysInfo() = default;

    virtual void init() = 0;
    virtual double cpuLoadAverage() = 0;
    virtual double memoryUsed() = 0;

protected:
    explicit SysInfo() = default;
};
