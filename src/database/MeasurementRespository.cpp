#include "MeasurementRespository.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

bool MeasurementRespository::insert(const Measurement &measurement)
{
    QSqlDatabase db = QSqlDatabase::database("main");

    QSqlQuery query(db);

    query.prepare(R"(
        INSERT INTO measurements
        (
            source_id,
            source_name,
            timestamp,
            value,
            unit
        )
        VALUES
        (
            :source_id,
            :source_name,
            :timestamp,
            :value,
            :unit
        )
    )");

    query.bindValue(":source_id", measurement.sourceId);
    query.bindValue(":source_name", measurement.sourceName);
    query.bindValue(":timestamp", measurement.timestamp.toString(Qt::ISODate));
    query.bindValue(":value", measurement.value);
    query.bindValue(":unit", measurement.unit);

    if(!query.exec())
    {
        qDebug() << "Insert failed:" << query.lastError().text();

        return false;
    }

    return true;
}