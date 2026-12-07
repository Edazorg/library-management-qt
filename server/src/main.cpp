#include <QCoreApplication>
#include <QDebug>

#include "db/database.hpp"
#include "server.hpp"

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    Database db("library.db");
    if (!db.open()) {
        qCritical() << "Failed to open database";
        return 1;
    }

    Server server(db);
    if (!server.start(9999))
        return 1;

    return app.exec();
}
