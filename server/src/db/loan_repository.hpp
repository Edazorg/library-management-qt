#pragma once

#include <QJsonObject>
#include <QSqlDatabase>
#include <QVector>

class LoanRepository
{
public:
    explicit LoanRepository(QSqlDatabase& db);

    QVector<QJsonObject> listAll() const;
    QJsonObject findById(int id) const;

    
    QJsonObject issue(int bookId, int readerId, const QString& dueAt, QString& errorMessage);

    
    bool returnBook(int loanId, QString& errorMessage);

private:
    QSqlDatabase& m_db;
};
