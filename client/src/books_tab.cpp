#include "books_tab.hpp"

#include <QHBoxLayout>
#include <QJsonArray>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>

#include "tcp_client.hpp"

BooksTab::BooksTab(TcpClient* client, QWidget* parent)
    : QWidget(parent)
    , m_client(client)
    , m_view(new QTableView(this))
    , m_model(new QStandardItemModel(this))
{
    m_model->setHorizontalHeaderLabels({"ID", "Название", "Автор", "ISBN", "Год", "Жанр", "Всего", "Доступно"});
    m_view->setModel(m_model);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);

    auto* refreshBtn = new QPushButton("Обновить", this);
    connect(refreshBtn, &QPushButton::clicked, this, &BooksTab::refresh);

    auto* layout = new QVBoxLayout(this);
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(refreshBtn);
    topLayout->addStretch();
    layout->addLayout(topLayout);
    layout->addWidget(m_view);
}

void BooksTab::refresh()
{
    m_client->sendCommand("list_books");
}

void BooksTab::onResponse(const QJsonObject& payload)
{
    const QJsonArray books = payload.value("books").toArray();
    m_model->removeRows(0, m_model->rowCount());

    for (const auto& value : books) {
        const QJsonObject book = value.toObject();
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(book.value("id").toInt()));
        row << new QStandardItem(book.value("title").toString());
        row << new QStandardItem(book.value("author").toString());
        row << new QStandardItem(book.value("isbn").toString());
        row << new QStandardItem(QString::number(book.value("year").toInt()));
        row << new QStandardItem(book.value("genre").toString());
        row << new QStandardItem(QString::number(book.value("total_copies").toInt()));
        row << new QStandardItem(QString::number(book.value("available_copies").toInt()));
        m_model->appendRow(row);
    }
}

void BooksTab::onError(const QString& message)
{
    m_model->removeRows(0, m_model->rowCount());
}
