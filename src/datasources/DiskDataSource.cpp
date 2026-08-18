#include "DiskDataSource.h"

#include <windows.h>

QString DiskDataSource::id() const
{
    return "disk";
}

QString DiskDataSource::name() const
{
    return "Disk Usage";
}

QString DiskDataSource::unit() const
{
    return "%";
}

double DiskDataSource::readValue()
{
    ULARGE_INTEGER freeBytes;
    ULARGE_INTEGER totalBytes;
    ULARGE_INTEGER totalFreeBytes;

    if(!GetDiskFreeSpaceExW(L"C:\\", &freeBytes, &totalBytes, &totalFreeBytes))
    {
        return -1.0;
    }

    if(totalBytes.QuadPart == 0)
    {
        return -1.0;
    }

    const double free = static_cast<double>(totalFreeBytes.QuadPart);

    const double total = static_cast<double>(totalBytes.QuadPart);

    const double used = total - free;

    return 100.0 * used / total;
}