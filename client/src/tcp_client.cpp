#include "tcp_client.hpp"

#include <QDebug>
#include <QJsonDocument>

#include "protocol.hpp"

TcpClient::TcpClient(QObject* parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
{
    connect(m_socket, &QTcpSocket::connected, this, &TcpClient::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &TcpClient::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &TcpClient::onReadyRead);
    connect(m_socket, &QTcpSocket::errorOccurred, this, &TcpClient::onSocketError);
}

void TcpClient::connectToServer(const QString& host, quint16 port)
{
    m_socket->connectToHost(host, port);
}

void TcpClient::sendCommand(const QString& cmd, const QJsonObject& payload)
{
    if (m_socket->state() != QAbstractSocket::ConnectedState) {
        emit errorReceived("Нет соединения с сервером");
        return;
    }

    m_socket->write(protocol::pack(cmd, payload));
    m_socket->flush();
}

void TcpClient::onConnected()
{
    qDebug() << "Connected to server";
    emit connected();
}

void TcpClient::onDisconnected()
{
    qDebug() << "Disconnected from server";
    emit disconnected();
}

void TcpClient::onReadyRead()
{
    m_buffer.append(m_socket->readAll());

    while (true) {
        if (m_buffer.size() < 4)
            return;

        QDataStream stream(m_buffer.left(4));
        stream.setByteOrder(QDataStream::BigEndian);
        quint32 length = 0;
        stream >> length;

        if (m_buffer.size() < 4 + static_cast<int>(length))
            return;

        const QByteArray json = m_buffer.mid(4, length);
        m_buffer.remove(0, 4 + length);

        const QJsonObject root = QJsonDocument::fromJson(json).object();
        if (root.value("status").toString() == "ok") {
            emit responseReceived("", root.value("payload").toObject());
        } else {
            emit errorReceived(root.value("message").toString());
        }
    }
}

void TcpClient::onSocketError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error)
    emit errorReceived(m_socket->errorString());
}
