#pragma once

#include <QDialog>
#include <QJsonObject>
#include <QVector>

class QComboBox;
class QDateEdit;

class IssueDialog : public QDialog
{
    Q_OBJECT
public:
    explicit IssueDialog(const QVector<QJsonObject>& books,
                         const QVector<QJsonObject>& readers,
                         QWidget* parent = nullptr);

    int bookId() const;
    int readerId() const;
    QString dueAt() const;

private:
    QComboBox* m_bookCombo;
    QComboBox* m_readerCombo;
    QDateEdit* m_dueDate;
    QVector<int> m_bookIds;
    QVector<int> m_readerIds;
};
