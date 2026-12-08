#include "readers_tab.hpp"

#include <QHBoxLayout>
#include <QJsonArray>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>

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

    auto* refreshBtn = new QPushButton("Обновить", this);
    connect(refreshBtn, &QPushButton::clicked, this, &ReadersTab::refresh);

    auto* layout = new QVBoxLayout(this);
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(refreshBtn);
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
    m_model->removeRows(0, m_model->rowCount());

    for (const auto& value : readers) {
        const QJsonObject reader = value.toObject();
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
    m_model->removeRows(0, m_model->rowCount());
}
