#include <QtTest>
#include <QSqlDatabase>
#include <QSqlQuery>

#include "db/book_repository.hpp"
#include "db/reader_repository.hpp"
#include "db/loan_repository.hpp"

class DatabaseTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();

    void testCreateTables();
    void testAddBook();
    void testUpdateBook();
    void testDeleteBook();
    void testAddReader();
    void testIssueAndReturnLoan();
    void testIssueUnavailableBook();

private:
    void createSchema();
    QSqlDatabase m_db;
};

void DatabaseTest::initTestCase()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE", "test_connection");
    m_db.setDatabaseName(":memory:");
    QVERIFY(m_db.open());
    createSchema();
}

void DatabaseTest::cleanupTestCase()
{
    m_db.close();
}

void DatabaseTest::createSchema()
{
    QSqlQuery query(m_db);

    QVERIFY(query.exec(R"(
        CREATE TABLE books (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            author TEXT NOT NULL,
            isbn TEXT,
            year INTEGER,
            genre TEXT,
            total_copies INTEGER NOT NULL DEFAULT 0,
            available_copies INTEGER NOT NULL DEFAULT 0
        )
    )"));

    QVERIFY(query.exec(R"(
        CREATE TABLE readers (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            full_name TEXT NOT NULL,
            phone TEXT,
            email TEXT,
            registered_at TEXT NOT NULL
        )
    )"));

    QVERIFY(query.exec(R"(
        CREATE TABLE loans (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            book_id INTEGER NOT NULL,
            reader_id INTEGER NOT NULL,
            issued_at TEXT NOT NULL,
            due_at TEXT NOT NULL,
            returned_at TEXT,
            FOREIGN KEY (book_id) REFERENCES books(id),
            FOREIGN KEY (reader_id) REFERENCES readers(id)
        )
    )"));
}

void DatabaseTest::testCreateTables()
{
    QVERIFY(m_db.tables().contains("books"));
    QVERIFY(m_db.tables().contains("readers"));
    QVERIFY(m_db.tables().contains("loans"));
}

void DatabaseTest::testAddBook()
{
    BookRepository repo(m_db);
    const QJsonObject book = repo.add({
        {"title", "Война и мир"},
        {"author", "Л. Н. Толстой"},
        {"isbn", "123"},
        {"year", 1869},
        {"genre", "Роман"},
        {"total_copies", 3},
        {"available_copies", 3}
    });

    QCOMPARE(book.value("title").toString(), QString("Война и мир"));
    QCOMPARE(book.value("total_copies").toInt(), 3);
    QVERIFY(book.value("id").toInt() > 0);
}

void DatabaseTest::testUpdateBook()
{
    BookRepository repo(m_db);
    const QJsonObject book = repo.add({
        {"title", "Преступление и наказание"},
        {"author", "Ф. М. Достоевский"},
        {"isbn", "456"},
        {"year", 1866},
        {"genre", "Роман"},
        {"total_copies", 2},
        {"available_copies", 2}
    });

    const int id = book.value("id").toInt();
    QVERIFY(repo.update(id, {
        {"title", "Идиот"},
        {"author", "Ф. М. Достоевский"},
        {"isbn", "456"},
        {"year", 1869},
        {"genre", "Роман"},
        {"total_copies", 2},
        {"available_copies", 1}
    }));

    const QJsonObject updated = repo.findById(id);
    QCOMPARE(updated.value("title").toString(), QString("Идиот"));
    QCOMPARE(updated.value("year").toInt(), 1869);
}

void DatabaseTest::testDeleteBook()
{
    BookRepository repo(m_db);
    const QJsonObject book = repo.add({
        {"title", "Удаляемая книга"},
        {"author", "Автор"},
        {"isbn", "789"},
        {"year", 2000},
        {"genre", "Тест"},
        {"total_copies", 1},
        {"available_copies", 1}
    });

    const int id = book.value("id").toInt();
    QVERIFY(repo.remove(id));
    QVERIFY(repo.findById(id).isEmpty());
}

void DatabaseTest::testAddReader()
{
    ReaderRepository repo(m_db);
    const QJsonObject reader = repo.add({
        {"full_name", "Иванов Иван"},
        {"phone", "+7-900-000-00-00"},
        {"email", "ivan@example.com"},
        {"registered_at", "2026-12-08"}
    });

    QCOMPARE(reader.value("full_name").toString(), QString("Иванов Иван"));
    QVERIFY(reader.value("id").toInt() > 0);
}

void DatabaseTest::testIssueAndReturnLoan()
{
    BookRepository books(m_db);
    ReaderRepository readers(m_db);
    LoanRepository loans(m_db);

    const QJsonObject book = books.add({
        {"title", "Тестовая книга"},
        {"author", "Автор"},
        {"isbn", "111"},
        {"year", 2020},
        {"genre", "Тест"},
        {"total_copies", 1},
        {"available_copies", 1}
    });

    const QJsonObject reader = readers.add({
        {"full_name", "Петров Пётр"},
        {"phone", ""},
        {"email", ""},
        {"registered_at", "2026-12-08"}
    });

    const int bookId = book.value("id").toInt();
    const int readerId = reader.value("id").toInt();

    QString error;
    const QJsonObject loan = loans.issue(bookId, readerId, "2026-12-22", error);
    QVERIFY2(!loan.isEmpty(), qPrintable(error));

    const QJsonObject updatedBook = books.findById(bookId);
    QCOMPARE(updatedBook.value("available_copies").toInt(), 0);

    QVERIFY(loans.returnBook(loan.value("id").toInt(), error));

    const QJsonObject afterReturn = books.findById(bookId);
    QCOMPARE(afterReturn.value("available_copies").toInt(), 1);
}

void DatabaseTest::testIssueUnavailableBook()
{
    BookRepository books(m_db);
    ReaderRepository readers(m_db);
    LoanRepository loans(m_db);

    const QJsonObject book = books.add({
        {"title", "Недоступная книга"},
        {"author", "Автор"},
        {"isbn", "222"},
        {"year", 2021},
        {"genre", "Тест"},
        {"total_copies", 0},
        {"available_copies", 0}
    });

    const QJsonObject reader = readers.add({
        {"full_name", "Сидоров Сидор"},
        {"phone", ""},
        {"email", ""},
        {"registered_at", "2026-12-08"}
    });

    QString error;
    const QJsonObject loan = loans.issue(
        book.value("id").toInt(),
        reader.value("id").toInt(),
        "2026-12-22",
        error);

    QVERIFY(loan.isEmpty());
    QVERIFY(!error.isEmpty());
}

QTEST_MAIN(DatabaseTest)
#include "database_test.moc"
