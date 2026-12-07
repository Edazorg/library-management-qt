#include "protocol.hpp"

#include <QDataStream>
#include <QIODevice>
#include <QJsonDocument>

namespace protocol {

namespace {


QByteArray packObject(const QJsonObject& obj)
{
    const QByteArray json = QJsonDocument(obj).toJson(QJsonDocument::Compact);

    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream.setByteOrder(QDataStream::BigEndian);
    stream << quint32(json.size());
    result.append(json);
    return result;
}

} 

QByteArray pack(const QString& cmd, const QJsonObject& payload)
{
    QJsonObject root;
    root["cmd"] = cmd;
    root["payload"] = payload;
    return packObject(root);
}

QByteArray packResponse(const QJsonObject& payload)
{
    QJsonObject root;
    root["status"] = "ok";
    root["payload"] = payload;
    return packObject(root);
}

QByteArray packError(const QString& message)
{
    QJsonObject root;
    root["status"] = "error";
    root["message"] = message;
    return packObject(root);
}

bool unpack(QByteArray& buffer, QString& cmd, QJsonObject& payload)
{
    if (buffer.size() < 4)
        return false;

    QDataStream stream(buffer.left(4));
    stream.setByteOrder(QDataStream::BigEndian);
    quint32 length = 0;
    stream >> length;

    if (buffer.size() < 4 + static_cast<int>(length))
        return false;

    const QByteArray json = buffer.mid(4, length);
    buffer.remove(0, 4 + length);

    const QJsonObject root = QJsonDocument::fromJson(json).object();
    cmd = root.value("cmd").toString();
    payload = root.value("payload").toObject();
    return true;
}

bool unpackResponse(const QByteArray& data, QJsonObject& payload, QString& errorMessage)
{
    QByteArray buffer = data;
    if (buffer.size() < 4)
        return false;

    QDataStream stream(buffer.left(4));
    stream.setByteOrder(QDataStream::BigEndian);
    quint32 length = 0;
    stream >> length;

    if (buffer.size() < 4 + static_cast<int>(length))
        return false;

    const QByteArray json = buffer.mid(4, length);
    const QJsonObject root = QJsonDocument::fromJson(json).object();

    if (root.value("status").toString() == "ok") {
        payload = root.value("payload").toObject();
        return true;
    }

    errorMessage = root.value("message").toString();
    return false;
}

} 
