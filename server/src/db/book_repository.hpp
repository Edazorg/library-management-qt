#pragma once

#include <QJsonObject>
#include <QSqlDatabase>
#include <QVector>


class BookRepository
{
public:
    explicit BookRepository(QSqlDatabase& db);

    QVector<QJsonObject> listAll() const;
    QJsonObject add(const QJsonObject& book);
    bool update(int id, const QJsonObject& book);
    bool remove(int id);
    QJsonObject findById(int id) const;

private:
    QSqlDatabase& m_db;
};
