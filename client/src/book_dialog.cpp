#include <QJsonArray>
#include "book_dialog.hpp"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPushButton>
#include <QSpinBox>
#include <QUrl>
#include <QVBoxLayout>

BookDialog::BookDialog(QWidget* parent)
    : QDialog(parent)
    , m_title(new QLineEdit(this))
    , m_author(new QLineEdit(this))
    , m_isbn(new QLineEdit(this))
    , m_year(new QSpinBox(this))
    , m_genre(new QLineEdit(this))
    , m_totalCopies(new QSpinBox(this))
    , m_network(new QNetworkAccessManager(this))
{
    m_year->setRange(0, 2100);
    m_totalCopies->setRange(0, 1000);

    auto* fillBtn = new QPushButton("Заполнить по ISBN", this);
    connect(fillBtn, &QPushButton::clicked, this, &BookDialog::onFillByIsbn);

    auto* isbnLayout = new QHBoxLayout();
    isbnLayout->addWidget(m_isbn);
    isbnLayout->addWidget(fillBtn);

    auto* form = new QFormLayout();
    form->addRow("Название:", m_title);
    form->addRow("Автор:", m_author);
    form->addRow("ISBN:", isbnLayout);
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
    resize(450, 350);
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

void BookDialog::onFillByIsbn()
{
    const QString isbn = m_isbn->text().trimmed();
    if (isbn.isEmpty()) {
        QMessageBox::information(this, "Внимание", "Введите ISBN");
        return;
    }

    const QUrl url("https://openlibrary.org/isbn/" + isbn + ".json");
    QNetworkRequest request(url);
    QNetworkReply* reply = m_network->get(request);
    connect(reply, &QNetworkReply::finished, this, &BookDialog::onNetworkReply);
}

void BookDialog::onNetworkReply()
{
    auto* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply)
        return;

    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::warning(this, "Ошибка", "Не удалось получить данные по ISBN:\n" + reply->errorString());
        return;
    }

    const QJsonObject data = QJsonDocument::fromJson(reply->readAll()).object();
    if (data.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Книга с таким ISBN не найдена");
        return;
    }

    m_title->setText(data.value("title").toString());

    const QJsonArray authors = data.value("authors").toArray();
    if (!authors.isEmpty()) {
        const QJsonObject author = authors.first().toObject();
        m_author->setText(author.value("name").toString());
    }

    if (data.contains("publish_date")) {
        const QString date = data.value("publish_date").toString();
        const QRegularExpression re("(\\d{4})");
        const auto match = re.match(date);
        if (match.hasMatch())
            m_year->setValue(match.captured(1).toInt());
    }
}
