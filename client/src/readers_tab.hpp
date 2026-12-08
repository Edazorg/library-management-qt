#pragma once

#include <QWidget>
#include <QTableView>
#include <QStandardItemModel>
#include <QJsonObject>

class TcpClient;

class ReadersTab : public QWidget
{
    Q_OBJECT
public:
    explicit ReadersTab(TcpClient* client, QWidget* parent = nullptr);

public slots:
    void refresh();
    void onResponse(const QJsonObject& payload);
    void onError(const QString& message);

private slots:
    void onAdd();
    void onEdit();
    void onDelete();

private:
    int selectedReaderId() const;

    TcpClient* m_client;
    QTableView* m_view;
    QStandardItemModel* m_model;
    QVector<QJsonObject> m_readers;
};
