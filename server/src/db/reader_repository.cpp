#include "reader_repository.hpp"

#include <QDateTime>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {

QJsonObject rowToJson(const QSqlQuery& query)
{
    QJsonObject reader;
    reader["id"] = query.value("id").toInt();
    reader["full_name"] = query.value("full_name").toString();
    reader["phone"] = query.value("phone").toString();
    reader["email"] = query.value("email").toString();
    reader["registered_at"] = query.value("registered_at").toString();
    return reader;
}

} 

ReaderRepository::ReaderRepository(QSqlDatabase& db)
    : m_db(db)
{
}

QVector<QJsonObject> ReaderRepository::listAll() const
{
    QVector<QJsonObject> result;
    QSqlQuery query(m_db);
    query.exec("SELECT * FROM readers ORDER BY id");

    while (query.next())
        result.append(rowToJson(query));

    return result;
}

QJsonObject ReaderRepository::add(const QJsonObject& reader)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO readers (full_name, phone, email, registered_at)
        VALUES (:full_name, :phone, :email, :registered_at)
    )");
    query.bindValue(":full_name", reader.value("full_name").toString());
    query.bindValue(":phone", reader.value("phone").toString());
    query.bindValue(":email", reader.value("email").toString());
    query.bindValue(":registered_at",
        reader.value("registered_at").toString(QDateTime::currentDateTime().toString(Qt::ISODate)));

    if (!query.exec()) {
        qWarning() << "Failed to add reader:" << query.lastError().text();
        return {};
    }

    const int id = query.lastInsertId().toInt();
    return findById(id);
}

bool ReaderRepository::update(int id, const QJsonObject& reader)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        UPDATE readers SET
            full_name = :full_name,
            phone = :phone,
            email = :email
        WHERE id = :id
    )");
    query.bindValue(":id", id);
    query.bindValue(":full_name", reader.value("full_name").toString());
    query.bindValue(":phone", reader.value("phone").toString());
    query.bindValue(":email", reader.value("email").toString());

    return query.exec();
}

bool ReaderRepository::remove(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM readers WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QJsonObject ReaderRepository::findById(int id) const
{
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM readers WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next())
        return {};

    return rowToJson(query);
}
