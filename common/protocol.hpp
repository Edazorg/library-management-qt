#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QString>

namespace protocol {


QByteArray pack(const QString& cmd, const QJsonObject& payload = {});


QByteArray packResponse(const QJsonObject& payload = {});


QByteArray packError(const QString& message);




bool unpack(QByteArray& buffer, QString& cmd, QJsonObject& payload);




bool unpackResponse(const QByteArray& data, QJsonObject& payload, QString& errorMessage);

} 
