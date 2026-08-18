#ifndef DATABASE_H
#define DATABASE_H

#include <QString>

class Database
{
public:
    bool initialize(const QString &databasePath);
    void close();

private:
    bool createTables();
};

#endif // DATABASE_H
