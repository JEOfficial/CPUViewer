#include "AcquisitionManager.h"
#include "Measurement.h"
#include "CpuDataSource.h"
#include "MemoryDataSource.h"
#include "DiskDataSource.h"

#include <windows.h>

AcquisitionManager::AcquisitionManager(QObject *parent) : QObject(parent)
{
    dataSources.push_back(std::make_unique<CpuDataSource>());

    dataSources.push_back(std::make_unique<MemoryDataSource>());

    dataSources.push_back(std::make_unique<DiskDataSource>());

    connect(&timer, &QTimer::timeout, this, &AcquisitionManager::acquireMeasurement);
}

void AcquisitionManager::start()
{
    timer.start(1000);
    qDebug() << "acquisition started!";
}

void AcquisitionManager::stop()
{
    timer.stop();
    qDebug() << "acquisition stopped!";
}

void AcquisitionManager::acquireMeasurement()
{
    for(const auto &source : dataSources)
    {
        if(source->id() != selectedSourceId)
        {
            continue;
        }

        const double value = source->readValue();

        if(value < 0.0)
        {
            continue;
        }

        Measurement measurement = Measurement(source->id(), source->name(), QDateTime::currentDateTime(), value, source->unit());

        qDebug() << source->id() << value;

        emit measurementReceived(measurement);
    }
}

void AcquisitionManager::setSource(const QString &sourceId)
{
    selectedSourceId = sourceId;
}