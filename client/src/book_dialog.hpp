#pragma once

#include <QDialog>
#include <QJsonObject>

class QLineEdit;
class QSpinBox;
class QNetworkAccessManager;

class BookDialog : public QDialog
{
    Q_OBJECT
public:
    explicit BookDialog(QWidget* parent = nullptr);

    void setBook(const QJsonObject& book);
    QJsonObject book() const;

private slots:
    void onFillByIsbn();
    void onNetworkReply();

private:
    QLineEdit* m_title;
    QLineEdit* m_author;
    QLineEdit* m_isbn;
    QSpinBox* m_year;
    QLineEdit* m_genre;
    QSpinBox* m_totalCopies;
    QNetworkAccessManager* m_network;
};
