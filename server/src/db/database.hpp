#pragma once

#include <QSqlDatabase>
#include <QString>


class Database
{
public:
    explicit Database(const QString& path);
    ~Database();

    bool open();
    QSqlDatabase& connection();

private:
    bool createTables();

    QString m_path;
    QSqlDatabase m_db;
};
