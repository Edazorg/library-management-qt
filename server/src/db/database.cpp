#include "database.hpp"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

Database::Database(const QString& path)
    : m_path(path)
{
}

Database::~Database()
{
    if (m_db.isOpen())
        m_db.close();
}

bool Database::open()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_path);

    if (!m_db.open()) {
        qWarning() << "Failed to open database:" << m_db.lastError().text();
        return false;
    }

    return createTables();
}

QSqlDatabase& Database::connection()
{
    return m_db;
}

bool Database::createTables()
{
    QSqlQuery query(m_db);

    const QString booksSql = R"(
        CREATE TABLE IF NOT EXISTS books (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            author TEXT NOT NULL,
            isbn TEXT,
            year INTEGER,
            genre TEXT,
            total_copies INTEGER NOT NULL DEFAULT 0,
            available_copies INTEGER NOT NULL DEFAULT 0
        )
    )";

    const QString readersSql = R"(
        CREATE TABLE IF NOT EXISTS readers (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            full_name TEXT NOT NULL,
            phone TEXT,
            email TEXT,
            registered_at TEXT NOT NULL
        )
    )";

    const QString loansSql = R"(
        CREATE TABLE IF NOT EXISTS loans (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            book_id INTEGER NOT NULL,
            reader_id INTEGER NOT NULL,
            issued_at TEXT NOT NULL,
            due_at TEXT NOT NULL,
            returned_at TEXT,
            FOREIGN KEY (book_id) REFERENCES books(id),
            FOREIGN KEY (reader_id) REFERENCES readers(id)
        )
    )";

    for (const QString& sql : {booksSql, readersSql, loansSql}) {
        if (!query.exec(sql)) {
            qWarning() << "Failed to create table:" << query.lastError().text();
            return false;
        }
    }

    return true;
}
