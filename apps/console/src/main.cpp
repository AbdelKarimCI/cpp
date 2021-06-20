#include "invoice/sample_data.hpp"
#include "invoice/service.hpp"

#include <chrono>
#include <format>
#include <iostream>
#include <limits>
#include <thread>
#include <string_view>

namespace
{
    using namespace invoice;

    void display_header()
    {
        std::cout << "=============================\n";
        std::cout << " Facturation - Console C++20 \n";
        std::cout << "=============================\n\n";
    }

    void list_clients(const invoice::InvoiceService<invoice::InMemoryRepository>& service)
    {
        const auto clients = service.clients();
        std::cout << std::format("Clients en portefeuille ({})\n", clients.size());
        for (const auto& client : clients)
        {
            std::cout << std::format(
                " - #{0}: {1} / contact: {2} / email: {3}\n",
                client.id,
                std::string_view{client.company},
                std::string_view{client.contact},
                std::string_view{client.email});
        }
        std::cout << '\n';
    }

    void list_invoices(const invoice::InvoiceService<invoice::InMemoryRepository>& service)
    {
        const auto invoices = service.invoices();
        std::cout << std::format("Factures émises ({})\n", invoices.size());
        for (const auto& invoice : invoices)
        {
            std::cout << service.format_invoice(invoice) << "\n";
        }
    }

    void display_totals(const invoice::InvoiceService<invoice::InMemoryRepository>& service)
    {
        const auto clients = service.clients();
        std::cout << "Total par client :\n";
        for (const auto& client : clients)
        {
            const auto summary = service.total_by_client(client.id);
            std::cout << std::format(
                " - {0}: HT {1:.2f} / Taxes {2:.2f} / TTC {3:.2f}\n",
                std::string_view{client.company},
                summary.subtotal,
                summary.taxes,
                summary.total);
        }
        std::cout << '\n';
    }

    void run_async_refresh(invoice::InvoiceService<invoice::InMemoryRepository>& service, std::stop_token token)
    {
        using namespace std::chrono_literals;
        while (!token.stop_requested())
        {
            std::this_thread::sleep_for(10s);
            const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
            std::cout << std::format("\n[{}] Rafraîchissement automatique...\n", now);
            display_totals(service);
        }
    }
} // namespace

int main()
{
    invoice::InMemoryRepository repository;
    invoice::sample::load_into(repository);
    invoice::InvoiceService service{repository};

    display_header();
    std::cout << "Chargement des données d'exemple...\n\n";

    std::jthread refresher{run_async_refresh, std::ref(service)};

    for (;;)
    {
        std::cout << "Menu:\n";
        std::cout << " 1. Lister les clients\n";
        std::cout << " 2. Lister les factures\n";
        std::cout << " 3. Totaux par client\n";
        std::cout << " 4. Quitter\n";
        std::cout << "> ";

        int choice{};
        if (!(std::cin >> choice))
        {
            std::cout << "Entrée invalide, merci de réessayer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cout << '\n';
        switch (choice)
        {
        case 1:
            list_clients(service);
            break;
        case 2:
            list_invoices(service);
            break;
        case 3:
            display_totals(service);
            break;
        case 4:
            std::cout << "À bientôt !\n";
            return 0;
        default:
            std::cout << "Choix non reconnu.\n\n";
            break;
        }
    }
}
