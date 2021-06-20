#include "MainWindow.h"

#include <chrono>
#include <format>
#include <numeric>
#include <string>

#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(invoice::InvoiceService<invoice::InMemoryRepository>& service, QWidget* parent)
    : QMainWindow(parent)
    , service_{service}
{
    build_ui();
    populate_clients();
    populate_invoices();
}

void MainWindow::build_ui()
{
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    total_label_ = new QLabel(tr("Vue d'ensemble de la facturation"), central);
    total_label_->setObjectName(QStringLiteral("totalLabel"));
    total_label_->setStyleSheet(QStringLiteral("font-size:18px; font-weight:bold;"));
    layout->addWidget(total_label_);

    clients_table_ = new QTableWidget(0, 4, central);
    clients_table_->setHorizontalHeaderLabels(
        {tr("Client"), tr("Sous-total HT"), tr("Taxes"), tr("Total TTC")});
    clients_table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(clients_table_);

    invoices_table_ = new QTableWidget(0, 5, central);
    invoices_table_->setHorizontalHeaderLabels(
        {tr("#"), tr("Client"), tr("Référence"), tr("Émise le"), tr("Total TTC")});
    invoices_table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(invoices_table_);

    setCentralWidget(central);
    setWindowTitle(tr("Facturation C++20"));
    resize(960, 640);
}

void MainWindow::populate_clients()
{
    const auto clients = service_.clients();
    clients_table_->setRowCount(static_cast<int>(clients.size()));

    int row = 0;
    for (const auto& client : clients)
    {
        const auto summary = service_.total_by_client(client.id);
        clients_table_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(client.company)));
        clients_table_->setItem(row, 1, new QTableWidgetItem(QString::number(summary.subtotal, 'f', 2)));
        clients_table_->setItem(row, 2, new QTableWidgetItem(QString::number(summary.taxes, 'f', 2)));
        clients_table_->setItem(row, 3, new QTableWidgetItem(QString::number(summary.total, 'f', 2)));
        ++row;
    }
}

void MainWindow::populate_invoices()
{
    const auto invoices = service_.invoices();
    invoices_table_->setRowCount(static_cast<int>(invoices.size()));

    int row = 0;
    for (const auto& invoice : invoices)
    {
        const auto client = service_.get_client(invoice.client_id);
        const QString client_name = client ? QString::fromStdString(client->company) : tr("Client inconnu");

        invoices_table_->setItem(row, 0, new QTableWidgetItem(QString::number(invoice.id)));
        invoices_table_->setItem(row, 1, new QTableWidgetItem(client_name));
        invoices_table_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(invoice.reference)));
        invoices_table_->setItem(row, 3, new QTableWidgetItem(
            QString::fromStdString(std::format("{:%d/%m/%Y}", invoice.issued_on))));
        invoices_table_->setItem(row, 4, new QTableWidgetItem(QString::number(invoice.total_with_tax(), 'f', 2)));
        ++row;
    }

    const auto total_ttc = std::accumulate(
        invoices.begin(), invoices.end(), 0.0, [](double acc, const invoice::Invoice& inv) {
            return acc + inv.total_with_tax();
        });
    total_label_->setText(tr("Total facturé TTC : %1 €").arg(total_ttc, 0, 'f', 2));
}
