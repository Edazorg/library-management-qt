#include "book_repository.hpp"

#include <QJsonValue>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {

QJsonObject rowToJson(const QSqlQuery& query)
{
    QJsonObject book;
    book["id"] = query.value("id").toInt();
    book["title"] = query.value("title").toString();
    book["author"] = query.value("author").toString();
    book["isbn"] = query.value("isbn").toString();
    book["year"] = query.value("year").toInt();
    book["genre"] = query.value("genre").toString();
    book["total_copies"] = query.value("total_copies").toInt();
    book["available_copies"] = query.value("available_copies").toInt();
    return book;
}

} 

BookRepository::BookRepository(QSqlDatabase& db)
    : m_db(db)
{
}

QVector<QJsonObject> BookRepository::listAll() const
{
    QVector<QJsonObject> result;
    QSqlQuery query(m_db);
    query.exec("SELECT * FROM books ORDER BY id");

    while (query.next())
        result.append(rowToJson(query));

    return result;
}

QJsonObject BookRepository::add(const QJsonObject& book)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO books (title, author, isbn, year, genre, total_copies, available_copies)
        VALUES (:title, :author, :isbn, :year, :genre, :total, :available)
    )");
    query.bindValue(":title", book.value("title").toString());
    query.bindValue(":author", book.value("author").toString());
    query.bindValue(":isbn", book.value("isbn").toString());
    query.bindValue(":year", book.value("year").toInt());
    query.bindValue(":genre", book.value("genre").toString());
    query.bindValue(":total", book.value("total_copies").toInt());
    query.bindValue(":available", book.value("available_copies").toInt());

    if (!query.exec()) {
        qWarning() << "Failed to add book:" << query.lastError().text();
        return {};
    }

    const int id = query.lastInsertId().toInt();
    return findById(id);
}

bool BookRepository::update(int id, const QJsonObject& book)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        UPDATE books SET
            title = :title,
            author = :author,
            isbn = :isbn,
            year = :year,
            genre = :genre,
            total_copies = :total,
            available_copies = :available
        WHERE id = :id
    )");
    query.bindValue(":id", id);
    query.bindValue(":title", book.value("title").toString());
    query.bindValue(":author", book.value("author").toString());
    query.bindValue(":isbn", book.value("isbn").toString());
    query.bindValue(":year", book.value("year").toInt());
    query.bindValue(":genre", book.value("genre").toString());
    query.bindValue(":total", book.value("total_copies").toInt());
    query.bindValue(":available", book.value("available_copies").toInt());

    return query.exec();
}

bool BookRepository::remove(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM books WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QJsonObject BookRepository::findById(int id) const
{
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM books WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next())
        return {};

    return rowToJson(query);
}
