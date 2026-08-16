#include "AcquisitionManager.h"

AcquisitionManager::AcquisitionManager(QObject *parent) : QObject(parent)
{
    //timer = new QTimer();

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
    const double cpuUsage = cpu.readValue();

    if(cpuUsage < 0.0)
    {
        return;
    }

    emit measurementReceived(cpuUsage);
}