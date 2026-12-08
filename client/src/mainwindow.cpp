#include "mainwindow.hpp"

#include <QDebug>
#include <QJsonArray>
#include <QTabWidget>
#include <QVBoxLayout>

#include "books_tab.hpp"
#include "readers_tab.hpp"
#include "loans_tab.hpp"
#include "tcp_client.hpp"

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
    , m_client(new TcpClient(this))
    , m_tabs(new QTabWidget(this))
    , m_booksTab(new BooksTab(m_client, this))
    , m_readersTab(new ReadersTab(m_client, this))
    , m_loansTab(new LoansTab(m_client, this))
{
    m_tabs->addTab(m_booksTab, "Книги");
    m_tabs->addTab(m_readersTab, "Читатели");
    m_tabs->addTab(m_loansTab, "Выдачи");

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_tabs);

    connect(m_client, &TcpClient::connected, this, &MainWindow::onConnected);
    connect(m_client, &TcpClient::disconnected, this, &MainWindow::onDisconnected);
    connect(m_client, &TcpClient::errorReceived, this, &MainWindow::onError);
    connect(m_client, &TcpClient::responseReceived, this, [this](const QString&, const QJsonObject& payload) {
        routeResponse(payload);
    });

    m_client->connectToServer("localhost", 9999);

    resize(900, 600);
    setWindowTitle("Библиотека");
}

void MainWindow::onConnected()
{
    qDebug() << "Connected to server";
    m_booksTab->refresh();
    m_readersTab->refresh();
    m_loansTab->refresh();
}

void MainWindow::onDisconnected()
{
    qDebug() << "Disconnected from server";
}

void MainWindow::onError(const QString& message)
{
    qDebug() << "Error:" << message;
}

void MainWindow::routeResponse(const QJsonObject& payload)
{
    if (payload.contains("books")) {
        m_booksTab->onResponse(payload);
        QVector<QJsonObject> books;
        for (const auto& v : payload.value("books").toArray())
            books.append(v.toObject());
        m_loansTab->setBooks(books);
    } else if (payload.contains("readers")) {
        m_readersTab->onResponse(payload);
        QVector<QJsonObject> readers;
        for (const auto& v : payload.value("readers").toArray())
            readers.append(v.toObject());
        m_loansTab->setReaders(readers);
    } else if (payload.contains("loans")) {
        m_loansTab->onResponse(payload);
    }
}
