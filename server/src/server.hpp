#pragma once

#include <QMap>
#include <QTcpServer>
#include <QTcpSocket>

#include "db/book_repository.hpp"
#include "db/loan_repository.hpp"
#include "db/reader_repository.hpp"

class Database;

class Server : public QTcpServer
{
    Q_OBJECT
public:
    explicit Server(Database& db, QObject* parent = nullptr);

    bool start(quint16 port);

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onReadyRead();

private:
    void handleCommand(QTcpSocket* socket, const QString& cmd, const QJsonObject& payload);

    Database& m_db;
    BookRepository m_books;
    ReaderRepository m_readers;
    LoanRepository m_loans;

    
    QMap<QTcpSocket*, QByteArray> m_buffers;
};
