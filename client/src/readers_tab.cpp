#include "readers_tab.hpp"

#include <QHBoxLayout>
#include <QJsonArray>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>

#include "reader_dialog.hpp"
#include "tcp_client.hpp"

ReadersTab::ReadersTab(TcpClient* client, QWidget* parent)
    : QWidget(parent)
    , m_client(client)
    , m_view(new QTableView(this))
    , m_model(new QStandardItemModel(this))
{
    m_model->setHorizontalHeaderLabels({"ID", "ФИО", "Телефон", "Email", "Дата регистрации"});
    m_view->setModel(m_model);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* refreshBtn = new QPushButton("Обновить", this);
    auto* addBtn = new QPushButton("Добавить", this);
    auto* editBtn = new QPushButton("Редактировать", this);
    auto* deleteBtn = new QPushButton("Удалить", this);

    connect(refreshBtn, &QPushButton::clicked, this, &ReadersTab::refresh);
    connect(addBtn, &QPushButton::clicked, this, &ReadersTab::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &ReadersTab::onEdit);
    connect(deleteBtn, &QPushButton::clicked, this, &ReadersTab::onDelete);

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

void ReadersTab::refresh()
{
    m_client->sendCommand("list_readers");
}

void ReadersTab::onResponse(const QJsonObject& payload)
{
    const QJsonArray readers = payload.value("readers").toArray();
    m_readers.clear();
    m_model->removeRows(0, m_model->rowCount());

    for (const auto& value : readers) {
        const QJsonObject reader = value.toObject();
        m_readers.append(reader);
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(reader.value("id").toInt()));
        row << new QStandardItem(reader.value("full_name").toString());
        row << new QStandardItem(reader.value("phone").toString());
        row << new QStandardItem(reader.value("email").toString());
        row << new QStandardItem(reader.value("registered_at").toString());
        m_model->appendRow(row);
    }
}

void ReadersTab::onError(const QString& message)
{
    QMessageBox::warning(this, "Ошибка", message);
}

int ReadersTab::selectedReaderId() const
{
    const auto index = m_view->currentIndex();
    if (!index.isValid() || index.row() >= m_readers.size())
        return -1;
    return m_readers[index.row()].value("id").toInt();
}

void ReadersTab::onAdd()
{
    ReaderDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    m_client->sendCommand("add_reader", dialog.reader());
    refresh();
}

void ReadersTab::onEdit()
{
    const int id = selectedReaderId();
    if (id < 0) {
        QMessageBox::information(this, "Внимание", "Выберите читателя");
        return;
    }

    ReaderDialog dialog(this);
    for (const auto& reader : m_readers) {
        if (reader.value("id").toInt() == id) {
            dialog.setReader(reader);
            break;
        }
    }

    if (dialog.exec() != QDialog::Accepted)
        return;

    QJsonObject data = dialog.reader();
    data["id"] = id;
    m_client->sendCommand("update_reader", data);
    refresh();
}

void ReadersTab::onDelete()
{
    const int id = selectedReaderId();
    if (id < 0) {
        QMessageBox::information(this, "Внимание", "Выберите читателя");
        return;
    }

    if (QMessageBox::question(this, "Подтверждение", "Удалить читателя?") != QMessageBox::Yes)
        return;

    m_client->sendCommand("delete_reader", {{"id", id}});
    refresh();
}
