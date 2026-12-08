#include "loans_tab.hpp"

#include <QHBoxLayout>
#include <QJsonArray>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>

#include "tcp_client.hpp"

LoansTab::LoansTab(TcpClient* client, QWidget* parent)
    : QWidget(parent)
    , m_client(client)
    , m_view(new QTableView(this))
    , m_model(new QStandardItemModel(this))
{
    m_model->setHorizontalHeaderLabels({"ID", "Книга", "Читатель", "Выдана", "Срок", "Возвращена"});
    m_view->setModel(m_model);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);

    auto* refreshBtn = new QPushButton("Обновить", this);
    connect(refreshBtn, &QPushButton::clicked, this, &LoansTab::refresh);

    auto* layout = new QVBoxLayout(this);
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(refreshBtn);
    topLayout->addStretch();
    layout->addLayout(topLayout);
    layout->addWidget(m_view);
}

void LoansTab::refresh()
{
    m_client->sendCommand("list_loans");
}

void LoansTab::onResponse(const QJsonObject& payload)
{
    const QJsonArray loans = payload.value("loans").toArray();
    m_model->removeRows(0, m_model->rowCount());

    for (const auto& value : loans) {
        const QJsonObject loan = value.toObject();
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(loan.value("id").toInt()));
        row << new QStandardItem(loan.value("book_title").toString());
        row << new QStandardItem(loan.value("reader_name").toString());
        row << new QStandardItem(loan.value("issued_at").toString());
        row << new QStandardItem(loan.value("due_at").toString());
        row << new QStandardItem(loan.value("returned_at").toString());
        m_model->appendRow(row);
    }
}

void LoansTab::onError(const QString& message)
{
    m_model->removeRows(0, m_model->rowCount());
}
