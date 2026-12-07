#pragma once

#include <QJsonObject>
#include <QSqlDatabase>
#include <QVector>

class ReaderRepository
{
public:
    explicit ReaderRepository(QSqlDatabase& db);

    QVector<QJsonObject> listAll() const;
    QJsonObject add(const QJsonObject& reader);
    bool update(int id, const QJsonObject& reader);
    bool remove(int id);
    QJsonObject findById(int id) const;

private:
    QSqlDatabase& m_db;
};
