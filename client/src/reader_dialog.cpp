#include "reader_dialog.hpp"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QVBoxLayout>

ReaderDialog::ReaderDialog(QWidget* parent)
    : QDialog(parent)
    , m_fullName(new QLineEdit(this))
    , m_phone(new QLineEdit(this))
    , m_email(new QLineEdit(this))
{
    auto* form = new QFormLayout();
    form->addRow("ФИО:", m_fullName);
    form->addRow("Телефон:", m_phone);
    form->addRow("Email:", m_email);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    setWindowTitle("Читатель");
    resize(400, 200);
}

void ReaderDialog::setReader(const QJsonObject& reader)
{
    m_fullName->setText(reader.value("full_name").toString());
    m_phone->setText(reader.value("phone").toString());
    m_email->setText(reader.value("email").toString());
}

QJsonObject ReaderDialog::reader() const
{
    QJsonObject reader;
    reader["full_name"] = m_fullName->text();
    reader["phone"] = m_phone->text();
    reader["email"] = m_email->text();
    return reader;
}
