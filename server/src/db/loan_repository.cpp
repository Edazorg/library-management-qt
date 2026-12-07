#include "loan_repository.hpp"

#include <QDateTime>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

LoanRepository::LoanRepository(QSqlDatabase& db)
    : m_db(db)
{
}

QVector<QJsonObject> LoanRepository::listAll() const
{
    QVector<QJsonObject> result;
    QSqlQuery query(m_db);
    query.exec(R"(
        SELECT loans.*, books.title AS book_title, readers.full_name AS reader_name
        FROM loans
        JOIN books ON books.id = loans.book_id
        JOIN readers ON readers.id = loans.reader_id
        ORDER BY loans.id
    )");

    while (query.next()) {
        QJsonObject loan;
        loan["id"] = query.value("id").toInt();
        loan["book_id"] = query.value("book_id").toInt();
        loan["reader_id"] = query.value("reader_id").toInt();
        loan["book_title"] = query.value("book_title").toString();
        loan["reader_name"] = query.value("reader_name").toString();
        loan["issued_at"] = query.value("issued_at").toString();
        loan["due_at"] = query.value("due_at").toString();
        loan["returned_at"] = query.value("returned_at").toString();
        result.append(loan);
    }

    return result;
}

QJsonObject LoanRepository::findById(int id) const
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT loans.*, books.title AS book_title, readers.full_name AS reader_name
        FROM loans
        JOIN books ON books.id = loans.book_id
        JOIN readers ON readers.id = loans.reader_id
        WHERE loans.id = :id
    )");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next())
        return {};

    QJsonObject loan;
    loan["id"] = query.value("id").toInt();
    loan["book_id"] = query.value("book_id").toInt();
    loan["reader_id"] = query.value("reader_id").toInt();
    loan["book_title"] = query.value("book_title").toString();
    loan["reader_name"] = query.value("reader_name").toString();
    loan["issued_at"] = query.value("issued_at").toString();
    loan["due_at"] = query.value("due_at").toString();
    loan["returned_at"] = query.value("returned_at").toString();
    return loan;
}

QJsonObject LoanRepository::issue(int bookId, int readerId, const QString& dueAt, QString& errorMessage)
{
    QSqlQuery check(m_db);
    check.prepare("SELECT available_copies FROM books WHERE id = :id");
    check.bindValue(":id", bookId);

    if (!check.exec() || !check.next()) {
        errorMessage = "Книга не найдена";
        return {};
    }

    if (check.value(0).toInt() <= 0) {
        errorMessage = "Нет доступных экземпляров";
        return {};
    }

    QSqlQuery insert(m_db);
    insert.prepare(R"(
        INSERT INTO loans (book_id, reader_id, issued_at, due_at)
        VALUES (:book_id, :reader_id, :issued_at, :due_at)
    )");
    insert.bindValue(":book_id", bookId);
    insert.bindValue(":reader_id", readerId);
    insert.bindValue(":issued_at", QDateTime::currentDateTime().toString(Qt::ISODate));
    insert.bindValue(":due_at", dueAt);

    if (!insert.exec()) {
        errorMessage = insert.lastError().text();
        return {};
    }

    QSqlQuery dec(m_db);
    dec.prepare("UPDATE books SET available_copies = available_copies - 1 WHERE id = :id");
    dec.bindValue(":id", bookId);
    dec.exec();

    return findById(insert.lastInsertId().toInt());
}

bool LoanRepository::returnBook(int loanId, QString& errorMessage)
{
    const QJsonObject loan = findById(loanId);
    if (loan.isEmpty()) {
        errorMessage = "Выдача не найдена";
        return false;
    }

    if (!loan.value("returned_at").toString().isEmpty()) {
        errorMessage = "Книга уже возвращена";
        return false;
    }

    QSqlQuery update(m_db);
    update.prepare("UPDATE loans SET returned_at = :returned_at WHERE id = :id");
    update.bindValue(":returned_at", QDateTime::currentDateTime().toString(Qt::ISODate));
    update.bindValue(":id", loanId);

    if (!update.exec()) {
        errorMessage = update.lastError().text();
        return false;
    }

    QSqlQuery inc(m_db);
    inc.prepare("UPDATE books SET available_copies = available_copies + 1 WHERE id = :id");
    inc.bindValue(":id", loan.value("book_id").toInt());
    inc.exec();

    return true;
}
