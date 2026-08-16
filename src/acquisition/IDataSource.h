#ifndef IDATASOURCE_H
#define IDATASOURCE_H

#pragma once

#include <QString>

class IDataSource
{
public:
    virtual ~IDataSource() = default;

    virtual QString id() const = 0;
    virtual QString name() const = 0;
    virtual QString unit() const = 0;

    virtual double readValue() = 0;
};

#endif // IDATASOURCE_H