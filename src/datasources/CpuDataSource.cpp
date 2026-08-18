#include "CpuDataSource.h"

#include <qdebug.h>
#include <windows.h>

namespace
{
    unsigned long long fileTimeToUInt64(const FILETIME& time)
    {
        ULARGE_INTEGER value;

        value.LowPart = time.dwLowDateTime;
        value.HighPart = time.dwHighDateTime;
        return value.QuadPart;
    }
}

QString CpuDataSource::id() const
{
    return "cpu";
}

QString CpuDataSource::name() const
{
    return "CPU Usage";
}

QString CpuDataSource::unit() const
{
    return "%";
}

double CpuDataSource::readValue()
{
    FILETIME idleTime;
    FILETIME kernelTime;
    FILETIME userTime;

    if(!GetSystemTimes(&idleTime, &kernelTime, &userTime))
    {
        return -1.0;
    }

    const auto idle = fileTimeToUInt64(idleTime);

    const auto kernel = fileTimeToUInt64(kernelTime);

    const auto user = fileTimeToUInt64(userTime);

    if(!hasPreviousMeasurement)
    {
        previousIdleTime = idle;
        previousKernelTime = kernel;
        previousUserTime = user;

        hasPreviousMeasurement = true;

        return 0.0;
    }

    const auto idleDelta = idle - previousIdleTime;

    const auto kernelDelta = kernel - previousKernelTime;

    const auto userDelta = user - previousUserTime;

    previousIdleTime = idle;
    previousKernelTime = kernel;
    previousUserTime = user;

    const auto totalDelta = kernelDelta + userDelta;

    if(totalDelta == 0)
    {
        return 0.0;
    }

    const auto busyDelta = totalDelta - idleDelta;

    const double result = 100.0 * static_cast<double>(busyDelta) / static_cast<double>(totalDelta);

    return result;
}