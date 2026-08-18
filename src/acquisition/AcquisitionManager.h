#ifndef ACQUISITIONMANAGER_H
#define ACQUISITIONMANAGER_H

#include "QObject"
#include "QTimer"
#include "QDateTime"

#include "IDataSource.h"

struct Measurement;

class AcquisitionManager : public QObject
{
    Q_OBJECT

public:
    explicit AcquisitionManager(QObject *parent = nullptr);

signals:
    void measurementReceived(const Measurement& measurement);

public slots:
    void start();
    void stop();

    void setSource(const QString &sourceId);

private slots:
    void acquireMeasurement();

private:
    QTimer timer;

    std::vector<std::unique_ptr<IDataSource>> dataSources;

    QString selectedSourceId;
};

#endif // ACQUISITIONMANAGER_H
