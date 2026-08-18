#include "Database.h"

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

bool Database::initialize(const QString &databasePath)
{
    if(QSqlDatabase::contains("main"))
    {
        QSqlDatabase db = QSqlDatabase::database("main");

        if(db.isOpen())
        {
            return true;
        }
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "main");

    db.setDatabaseName(databasePath);

    if(!db.open())
    {
        qDebug() << "Database error:" << db.lastError().text();

        return false;
    }

    return createTables();
}

bool Database::createTables()
{
    QSqlDatabase db = QSqlDatabase::database("main");

    QSqlQuery query(db);

    const QString sql = R"(CREATE TABLE IF NOT EXISTS measurements(id INTEGER PRIMARY KEY AUTOINCREMENT, source_id TEXT NOT NULL, source_name TEXT NOT NULL, timestamp TEXT NOT NULL, value REAL NOT NULL, unit TEXT NOT NULL))";

    if(!query.exec(sql))
    {
        qDebug() << "Table creation failed:" << query.lastError().text();

        return false;
    }

    return true;
}