#pragma once

#include <QDialog>
#include <QJsonObject>

class QLineEdit;

class ReaderDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ReaderDialog(QWidget* parent = nullptr);

    void setReader(const QJsonObject& reader);
    QJsonObject reader() const;

private:
    QLineEdit* m_fullName;
    QLineEdit* m_phone;
    QLineEdit* m_email;
};
