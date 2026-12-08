#include "loans_tab.hpp"

#include <QHBoxLayout>
#include <QJsonArray>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>

#include "issue_dialog.hpp"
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
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* refreshBtn = new QPushButton("Обновить", this);
    auto* issueBtn = new QPushButton("Выдать", this);
    auto* returnBtn = new QPushButton("Вернуть", this);

    connect(refreshBtn, &QPushButton::clicked, this, &LoansTab::refresh);
    connect(issueBtn, &QPushButton::clicked, this, &LoansTab::onIssue);
    connect(returnBtn, &QPushButton::clicked, this, &LoansTab::onReturn);

    auto* layout = new QVBoxLayout(this);
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(refreshBtn);
    topLayout->addWidget(issueBtn);
    topLayout->addWidget(returnBtn);
    topLayout->addStretch();
    layout->addLayout(topLayout);
    layout->addWidget(m_view);
}

void LoansTab::setBooks(const QVector<QJsonObject>& books)
{
    m_books = books;
}

void LoansTab::setReaders(const QVector<QJsonObject>& readers)
{
    m_readers = readers;
}

void LoansTab::refresh()
{
    m_client->sendCommand("list_loans");
}

void LoansTab::onResponse(const QJsonObject& payload)
{
    const QJsonArray loans = payload.value("loans").toArray();
    m_loans.clear();
    m_model->removeRows(0, m_model->rowCount());

    for (const auto& value : loans) {
        const QJsonObject loan = value.toObject();
        m_loans.append(loan);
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
    QMessageBox::warning(this, "Ошибка", message);
}

int LoansTab::selectedLoanId() const
{
    const auto index = m_view->currentIndex();
    if (!index.isValid() || index.row() >= m_loans.size())
        return -1;
    return m_loans[index.row()].value("id").toInt();
}

void LoansTab::onIssue()
{
    IssueDialog dialog(m_books, m_readers, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    QJsonObject payload;
    payload["book_id"] = dialog.bookId();
    payload["reader_id"] = dialog.readerId();
    payload["due_at"] = dialog.dueAt();
    m_client->sendCommand("issue_loan", payload);
    refresh();
}

void LoansTab::onReturn()
{
    const int id = selectedLoanId();
    if (id < 0) {
        QMessageBox::information(this, "Внимание", "Выберите выдачу");
        return;
    }

    m_client->sendCommand("return_loan", {{"id", id}});
    refresh();
}
