#pragma once

#include <QWidget>
#include <QTableView>
#include <QStandardItemModel>
#include <QJsonObject>

class TcpClient;

class LoansTab : public QWidget
{
    Q_OBJECT
public:
    explicit LoansTab(TcpClient* client, QWidget* parent = nullptr);

    void setBooks(const QVector<QJsonObject>& books);
    void setReaders(const QVector<QJsonObject>& readers);

public slots:
    void refresh();
    void onResponse(const QJsonObject& payload);
    void onError(const QString& message);

private slots:
    void onIssue();
    void onReturn();

private:
    int selectedLoanId() const;

    TcpClient* m_client;
    QTableView* m_view;
    QStandardItemModel* m_model;
    QVector<QJsonObject> m_loans;
    QVector<QJsonObject> m_books;
    QVector<QJsonObject> m_readers;
};
