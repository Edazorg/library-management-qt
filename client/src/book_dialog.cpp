#include "book_dialog.hpp"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QVBoxLayout>

BookDialog::BookDialog(QWidget* parent)
    : QDialog(parent)
    , m_title(new QLineEdit(this))
    , m_author(new QLineEdit(this))
    , m_isbn(new QLineEdit(this))
    , m_year(new QSpinBox(this))
    , m_genre(new QLineEdit(this))
    , m_totalCopies(new QSpinBox(this))
{
    m_year->setRange(0, 2100);
    m_totalCopies->setRange(0, 1000);

    auto* form = new QFormLayout();
    form->addRow("Название:", m_title);
    form->addRow("Автор:", m_author);
    form->addRow("ISBN:", m_isbn);
    form->addRow("Год:", m_year);
    form->addRow("Жанр:", m_genre);
    form->addRow("Всего экземпляров:", m_totalCopies);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    setWindowTitle("Книга");
    resize(400, 300);
}

void BookDialog::setBook(const QJsonObject& book)
{
    m_title->setText(book.value("title").toString());
    m_author->setText(book.value("author").toString());
    m_isbn->setText(book.value("isbn").toString());
    m_year->setValue(book.value("year").toInt());
    m_genre->setText(book.value("genre").toString());
    m_totalCopies->setValue(book.value("total_copies").toInt());
}

QJsonObject BookDialog::book() const
{
    QJsonObject book;
    book["title"] = m_title->text();
    book["author"] = m_author->text();
    book["isbn"] = m_isbn->text();
    book["year"] = m_year->value();
    book["genre"] = m_genre->text();
    book["total_copies"] = m_totalCopies->value();
    book["available_copies"] = m_totalCopies->value();
    return book;
}
