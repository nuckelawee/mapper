#pragma once

#include <QSqlDatabase>

class Database {
public:
    static bool initialize();

private:
    static bool createTables(QSqlDatabase &db);
    static bool seedData(QSqlDatabase &db);
};
