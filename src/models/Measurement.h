#ifndef MEASUREMENT_H
#define MEASUREMENT_H

#include <QString>
#include <QDateTime>

struct Measurement
{
    //Measurement(const QString &sourceId, const QString &sourceName, const QDateTime &timestamp, double value, const QString &unit);

    Measurement(QString sourceId, QString sourceName, QDateTime timestamp, double value, QString unit)
    {
        this->sourceId = sourceId;
        this->sourceName = sourceName;
        this->timestamp = timestamp;
        this->value = value;
        this->unit = unit;
    }
    QString sourceId;
    QString sourceName;
    QDateTime timestamp;
    double value;
    QString unit;
};

#endif // MEASUREMENT_H