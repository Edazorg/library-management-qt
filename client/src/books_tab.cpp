#include "books_tab.hpp"

#include <QHBoxLayout>
#include <QJsonArray>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>

#include "book_dialog.hpp"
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
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* refreshBtn = new QPushButton("Обновить", this);
    auto* addBtn = new QPushButton("Добавить", this);
    auto* editBtn = new QPushButton("Редактировать", this);
    auto* deleteBtn = new QPushButton("Удалить", this);

    connect(refreshBtn, &QPushButton::clicked, this, &BooksTab::refresh);
    connect(addBtn, &QPushButton::clicked, this, &BooksTab::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &BooksTab::onEdit);
    connect(deleteBtn, &QPushButton::clicked, this, &BooksTab::onDelete);

    auto* layout = new QVBoxLayout(this);
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(refreshBtn);
    topLayout->addWidget(addBtn);
    topLayout->addWidget(editBtn);
    topLayout->addWidget(deleteBtn);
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
    m_books.clear();
    m_model->removeRows(0, m_model->rowCount());

    for (const auto& value : books) {
        const QJsonObject book = value.toObject();
        m_books.append(book);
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
    QMessageBox::warning(this, "Ошибка", message);
}

int BooksTab::selectedBookId() const
{
    const auto index = m_view->currentIndex();
    if (!index.isValid() || index.row() >= m_books.size())
        return -1;
    return m_books[index.row()].value("id").toInt();
}

void BooksTab::onAdd()
{
    BookDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    m_client->sendCommand("add_book", dialog.book());
    refresh();
}

void BooksTab::onEdit()
{
    const int id = selectedBookId();
    if (id < 0) {
        QMessageBox::information(this, "Внимание", "Выберите книгу");
        return;
    }

    BookDialog dialog(this);
    for (const auto& book : m_books) {
        if (book.value("id").toInt() == id) {
            dialog.setBook(book);
            break;
        }
    }

    if (dialog.exec() != QDialog::Accepted)
        return;

    QJsonObject data = dialog.book();
    data["id"] = id;
    m_client->sendCommand("update_book", data);
    refresh();
}

void BooksTab::onDelete()
{
    const int id = selectedBookId();
    if (id < 0) {
        QMessageBox::information(this, "Внимание", "Выберите книгу");
        return;
    }

    if (QMessageBox::question(this, "Подтверждение", "Удалить книгу?") != QMessageBox::Yes)
        return;

    m_client->sendCommand("delete_book", {{"id", id}});
    refresh();
}
