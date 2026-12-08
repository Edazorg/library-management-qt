#pragma once

#include <QWidget>

class TcpClient;
class QTabWidget;
class BooksTab;
class ReadersTab;
class LoansTab;

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onConnected();
    void onDisconnected();
    void onError(const QString& message);

private:
    void routeResponse(const QJsonObject& payload);

    TcpClient* m_client;
    QTabWidget* m_tabs;
    BooksTab* m_booksTab;
    ReadersTab* m_readersTab;
    LoansTab* m_loansTab;
};
