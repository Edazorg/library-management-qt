#include "issue_dialog.hpp"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>

IssueDialog::IssueDialog(const QVector<QJsonObject>& books,
                         const QVector<QJsonObject>& readers,
                         QWidget* parent)
    : QDialog(parent)
    , m_bookCombo(new QComboBox(this))
    , m_readerCombo(new QComboBox(this))
    , m_dueDate(new QDateEdit(this))
{
    for (const auto& book : books) {
        if (book.value("available_copies").toInt() <= 0)
            continue;
        m_bookIds.append(book.value("id").toInt());
        m_bookCombo->addItem(book.value("title").toString());
    }

    for (const auto& reader : readers) {
        m_readerIds.append(reader.value("id").toInt());
        m_readerCombo->addItem(reader.value("full_name").toString());
    }

    m_dueDate->setDate(QDate::currentDate().addDays(14));
    m_dueDate->setCalendarPopup(true);

    auto* form = new QFormLayout();
    form->addRow("Книга:", m_bookCombo);
    form->addRow("Читатель:", m_readerCombo);
    form->addRow("Вернуть до:", m_dueDate);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    setWindowTitle("Выдать книгу");
    resize(400, 200);
}

int IssueDialog::bookId() const
{
    const int index = m_bookCombo->currentIndex();
    return index >= 0 && index < m_bookIds.size() ? m_bookIds[index] : -1;
}

int IssueDialog::readerId() const
{
    const int index = m_readerCombo->currentIndex();
    return index >= 0 && index < m_readerIds.size() ? m_readerIds[index] : -1;
}

QString IssueDialog::dueAt() const
{
    return m_dueDate->date().toString(Qt::ISODate);
}
