#ifndef DISKDATASOURCE_H
#define DISKDATASOURCE_H

#include "IDataSource.h"

class DiskDataSource : public IDataSource
{
public:
    QString id() const override;
    QString name() const override;
    QString unit() const override;

    double readValue() override;
};

#endif // DISKDATASOURCE_H
