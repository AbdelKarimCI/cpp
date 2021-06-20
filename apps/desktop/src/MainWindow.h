#pragma once

#include "invoice/service.hpp"

#include <QMainWindow>
#include <memory>

class QTableWidget;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(invoice::InvoiceService<invoice::InMemoryRepository>& service, QWidget* parent = nullptr);

private:
    void build_ui();
    void populate_clients();
    void populate_invoices();

    invoice::InvoiceService<invoice::InMemoryRepository>& service_;
    QTableWidget* clients_table_{};
    QTableWidget* invoices_table_{};
    QLabel* total_label_{};
};

