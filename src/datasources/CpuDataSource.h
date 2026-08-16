#ifndef CPUDATASOURCE_H
#define CPUDATASOURCE_H

#include "IDataSource.h"

class CpuDataSource : public IDataSource
{
public:
    QString id() const override;
    QString name() const override;
    QString unit() const override;

    double readValue() override;

private:
    unsigned long long previousIdleTime = 0;
    unsigned long long previousKernelTime = 0;
    unsigned long long previousUserTime = 0;

    bool hasPreviousMeasurement = false;
};

#endif // CPUDATASOURCE_H
