#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QObject>
#include <QTcpSocket>

class TcpClient : public QObject
{
    Q_OBJECT
public:
    explicit TcpClient(QObject* parent = nullptr);

    void connectToServer(const QString& host, quint16 port);
    void sendCommand(const QString& cmd, const QJsonObject& payload = {});

signals:
    void connected();
    void disconnected();
    void responseReceived(const QString& cmd, const QJsonObject& payload);
    void errorReceived(const QString& message);

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onSocketError(QAbstractSocket::SocketError error);

private:
    QTcpSocket* m_socket;
    QByteArray m_buffer;
};
