#include "MemoryDataSource.h"

#include <windows.h>

QString MemoryDataSource::id() const
{
    return "memory";
}

QString MemoryDataSource::name() const
{
    return "Memory Usage";
}

QString MemoryDataSource::unit() const
{
    return "%";
}

double MemoryDataSource::readValue()
{
    MEMORYSTATUSEX status;

    status.dwLength = sizeof(status);

    if(!GlobalMemoryStatusEx(&status))
    {
        return -1.0;
    }

    return static_cast<double>(status.dwMemoryLoad);
}