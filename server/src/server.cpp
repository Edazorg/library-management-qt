#include "server.hpp"

#include <QDebug>
#include <QJsonArray>
#include <QJsonObject>

#include "db/database.hpp"
#include "protocol.hpp"

Server::Server(Database& db, QObject* parent)
    : QTcpServer(parent)
    , m_db(db)
    , m_books(db.connection())
    , m_readers(db.connection())
    , m_loans(db.connection())
{
}

bool Server::start(quint16 port)
{
    if (!listen(QHostAddress::Any, port)) {
        qWarning() << "Unable to start server on port" << port;
        return false;
    }

    connect(this, &QTcpServer::newConnection, this, &Server::onNewConnection);
    qDebug() << "Server started on port" << port;
    return true;
}

void Server::onNewConnection()
{
    while (hasPendingConnections()) {
        QTcpSocket* socket = nextPendingConnection();
        m_buffers.insert(socket, {});

        connect(socket, &QTcpSocket::readyRead, this, &Server::onReadyRead);
        connect(socket, &QTcpSocket::disconnected, this, &Server::onClientDisconnected);

        qDebug() << "New client connected:" << socket->peerAddress().toString();
    }
}

void Server::onClientDisconnected()
{
    auto* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket)
        return;

    qDebug() << "Client disconnected:" << socket->peerAddress().toString();
    m_buffers.remove(socket);
    socket->deleteLater();
}

void Server::onReadyRead()
{
    auto* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket)
        return;

    m_buffers[socket].append(socket->readAll());

    QString cmd;
    QJsonObject payload;
    while (protocol::unpack(m_buffers[socket], cmd, payload))
        handleCommand(socket, cmd, payload);
}

void Server::handleCommand(QTcpSocket* socket, const QString& cmd, const QJsonObject& payload)
{
    qDebug() << "Command:" << cmd << "payload:" << payload;
    QByteArray response;

    if (cmd == "ping") {
        QJsonObject result;
        result["message"] = "pong";
        response = protocol::packResponse(result);
    }
    else if (cmd == "list_books") {
        QJsonArray arr;
        for (const auto& book : m_books.listAll())
            arr.append(book);
        QJsonObject result;
        result["books"] = arr;
        response = protocol::packResponse(result);
    }
    else if (cmd == "add_book") {
        const QJsonObject book = m_books.add(payload);
        if (book.isEmpty()) {
            response = protocol::packError("Не удалось добавить книгу");
        } else {
            QJsonObject result;
            result["book"] = book;
            response = protocol::packResponse(result);
        }
    }
    else if (cmd == "update_book") {
        const int id = payload.value("id").toInt();
        QJsonObject data = payload;
        data.remove("id");
        if (m_books.update(id, data)) {
            response = protocol::packResponse({{"book", m_books.findById(id)}});
        } else {
            response = protocol::packError("Не удалось обновить книгу");
        }
    }
    else if (cmd == "delete_book") {
        const int id = payload.value("id").toInt();
        if (m_books.remove(id))
            response = protocol::packResponse({{"deleted", id}});
        else
            response = protocol::packError("Не удалось удалить книгу");
    }
    else if (cmd == "list_readers") {
        QJsonArray arr;
        for (const auto& reader : m_readers.listAll())
            arr.append(reader);
        response = protocol::packResponse({{"readers", arr}});
    }
    else if (cmd == "add_reader") {
        const QJsonObject reader = m_readers.add(payload);
        if (reader.isEmpty())
            response = protocol::packError("Не удалось добавить читателя");
        else
            response = protocol::packResponse({{"reader", reader}});
    }
    else if (cmd == "update_reader") {
        const int id = payload.value("id").toInt();
        QJsonObject data = payload;
        data.remove("id");
        if (m_readers.update(id, data))
            response = protocol::packResponse({{"reader", m_readers.findById(id)}});
        else
            response = protocol::packError("Не удалось обновить читателя");
    }
    else if (cmd == "delete_reader") {
        const int id = payload.value("id").toInt();
        if (m_readers.remove(id))
            response = protocol::packResponse({{"deleted", id}});
        else
            response = protocol::packError("Не удалось удалить читателя");
    }
    else if (cmd == "list_loans") {
        QJsonArray arr;
        for (const auto& loan : m_loans.listAll())
            arr.append(loan);
        response = protocol::packResponse({{"loans", arr}});
    }
    else if (cmd == "issue_loan") {
        QString error;
        const QJsonObject loan = m_loans.issue(
            payload.value("book_id").toInt(),
            payload.value("reader_id").toInt(),
            payload.value("due_at").toString(),
            error);
        if (loan.isEmpty())
            response = protocol::packError(error);
        else
            response = protocol::packResponse({{"loan", loan}});
    }
    else if (cmd == "return_loan") {
        QString error;
        const int id = payload.value("id").toInt();
        if (m_loans.returnBook(id, error))
            response = protocol::packResponse({{"returned", id}});
        else
            response = protocol::packError(error);
    }
    else {
        response = protocol::packError("Неизвестная команда: " + cmd);
    }

    socket->write(response);
    socket->flush();
}
