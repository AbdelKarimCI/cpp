#pragma once

#include "entities.hpp"
#include "repository.hpp"

#include <format>
#include <map>
#include <ranges>
#include <sstream>
#include <string_view>

namespace invoice
{
    struct PricingSummary
    {
        double subtotal{};
        double taxes{};
        double total{};
    };

    template <repository Repository>
    class InvoiceService
    {
    public:
        explicit InvoiceService(Repository& repository)
            : repository_{repository}
        {
        }

        void upsert(Client client)
        {
            repository_.upsert_client(std::move(client));
        }

        void upsert(Product product)
        {
            repository_.upsert_product(std::move(product));
        }

        void upsert(Invoice invoice)
        {
            repository_.upsert_invoice(std::move(invoice));
        }

        [[nodiscard]] auto clients() const
        {
            return repository_.clients();
        }

        [[nodiscard]] auto products() const
        {
            return repository_.products();
        }

        [[nodiscard]] auto get_client(id_t id) const
        {
            return repository_.get_client(id);
        }

        [[nodiscard]] auto get_product(id_t id) const
        {
            return repository_.get_product(id);
        }

        [[nodiscard]] auto get_invoice(id_t id) const
        {
            return repository_.get_invoice(id);
        }

        [[nodiscard]] auto invoices() const
        {
            return repository_.invoices();
        }

        [[nodiscard]] auto total_by_client(id_t client_id) const -> PricingSummary
        {
            const auto invoices = repository_.invoices();
            const auto filtered = invoices | std::views::filter([client_id](const Invoice& invoice) {
                return invoice.client_id == client_id;
            });

            PricingSummary summary{};
            for (const auto& invoice : filtered)
            {
                summary.subtotal += invoice.total_before_tax();
                summary.taxes += invoice.total_tax();
            }
            summary.total = summary.subtotal + summary.taxes;
            return summary;
        }

        [[nodiscard]] auto invoices_by_year(std::chrono::year year) const
        {
            auto invoices = repository_.invoices();
            std::ranges::sort(invoices, std::less<>{}, [](const Invoice& invoice) {
                return invoice.issued_on;
            });

            std::map<std::uint32_t, std::vector<Invoice>> result;
            for (const auto& inv : invoices)
            {
                const auto y = std::chrono::year_month_day{inv.issued_on}.year();
                if (y == year)
                {
                    const auto month = static_cast<std::uint32_t>(std::chrono::year_month_day{inv.issued_on}.month());
                    result[month].push_back(inv);
                }
            }
            return result;
        }

        [[nodiscard]] auto format_invoice(const Invoice& invoice) const -> std::string
        {
            std::ostringstream out;
            out << std::format("Facture #{0} - Référence {1}\n", invoice.id, std::string_view{invoice.reference});
            if (const auto client = repository_.get_client(invoice.client_id))
            {
                out << std::format(
                    "Client: {0} ({1})\n", std::string_view{client->company}, std::string_view{client->contact});
            }
            out << std::format("Émise le: {:%d/%m/%Y}\n", invoice.issued_on);
            out << std::format("Échéance: {:%d/%m/%Y}\n", invoice.due_on);
            out << "----------------------------------------\n";
            out << "Description\tQté\tPU HT\tTaxe\tTotal TTC\n";
            for (const auto& line : invoice.lines)
            {
                out << std::format(
                    "{0}\t{1}\t{2:.2f}\t{3:.2f}\t{4:.2f}\n",
                    std::string_view{line.description},
                    line.quantity,
                    line.unit_price,
                    line.total_tax(),
                    line.total_with_tax());
            }
            out << "----------------------------------------\n";
            out << std::format("Sous-total HT: {0:.2f}\n", invoice.total_before_tax());
            out << std::format("Taxes: {0:.2f}\n", invoice.total_tax());
            out << std::format("Total TTC: {0:.2f}\n", invoice.total_with_tax());
            if (invoice.notes)
            {
                out << std::format("\nNotes:\n{0}\n", std::string_view{*invoice.notes});
            }
            return out.str();
        }

    private:
        Repository& repository_;
    };
} // namespace invoice
