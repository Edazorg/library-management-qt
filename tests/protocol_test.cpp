#include <QtTest>
#include <QJsonObject>

#include "protocol.hpp"

class ProtocolTest : public QObject
{
    Q_OBJECT
private slots:
    void testPackUnpack();
    void testPackResponse();
    void testPackError();
    void testUnpackIncomplete();
};

void ProtocolTest::testPackUnpack()
{
    const QByteArray packed = protocol::pack("ping", {{"key", "value"}});
    QByteArray buffer = packed;

    QString cmd;
    QJsonObject payload;
    QVERIFY(protocol::unpack(buffer, cmd, payload));
    QCOMPARE(cmd, QString("ping"));
    QCOMPARE(payload.value("key").toString(), QString("value"));
    QVERIFY(buffer.isEmpty());
}

void ProtocolTest::testPackResponse()
{
    const QByteArray packed = protocol::packResponse({{"result", 42}});
    QByteArray buffer = packed;

    QString cmd;
    QJsonObject payload;
    QVERIFY(protocol::unpack(buffer, cmd, payload));
    QCOMPARE(payload.value("result").toInt(), 42);
}

void ProtocolTest::testPackError()
{
    const QByteArray packed = protocol::packError("something went wrong");
    QByteArray buffer = packed;

    QString cmd;
    QJsonObject payload;
    QVERIFY(protocol::unpack(buffer, cmd, payload));
    QCOMPARE(cmd, QString(""));
}

void ProtocolTest::testUnpackIncomplete()
{
    QByteArray buffer = protocol::pack("list_books");
    buffer.chop(3);

    QString cmd;
    QJsonObject payload;
    QVERIFY(!protocol::unpack(buffer, cmd, payload));
}

QTEST_MAIN(ProtocolTest)
#include "protocol_test.moc"
