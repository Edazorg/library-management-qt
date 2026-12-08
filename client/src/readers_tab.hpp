#pragma once

#include <QWidget>
#include <QTableView>
#include <QStandardItemModel>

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

private:
    TcpClient* m_client;
    QTableView* m_view;
    QStandardItemModel* m_model;
};
