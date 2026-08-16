#ifndef ACQUISITIONMANAGER_H
#define ACQUISITIONMANAGER_H

#include "QObject"
#include "QTimer"
#include "QDateTime"

#include "CpuDataSource.h"

class AcquisitionManager : public QObject
{
    Q_OBJECT

public:
    explicit AcquisitionManager(QObject *parent = nullptr);

signals:
    //void measurementReceived(CpuDataSource *CpuDataSource);
    void measurementReceived(double value);

public slots:
    void start();
    void stop();

private slots:
    void acquireMeasurement();

private:
    QTimer timer;
    CpuDataSource cpu;
};

#endif // ACQUISITIONMANAGER_H
