#ifndef MEMORYDATASOURCE_H
#define MEMORYDATASOURCE_H

#include "IDataSource.h"

class MemoryDataSource : public IDataSource
{
public:
    QString id() const override;
    QString name() const override;
    QString unit() const override;

    double readValue() override;
};

#endif // MEMORYDATASOURCE_H
