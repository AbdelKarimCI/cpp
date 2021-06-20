#include "invoice/sample_data.hpp"
#include "invoice/service.hpp"

#include <cassert>
#include <chrono>
#include <ranges>
#include <iterator>

using namespace invoice;

int main()
{
    InMemoryRepository repository;
    sample::load_into(repository);
    InvoiceService service{repository};

    {
        const auto clients = service.clients();
        assert(clients.size() == 3);
    }

    {
        const auto invoices = service.invoices();
        assert(!invoices.empty());
        const auto overdue = invoices | std::views::filter([](const Invoice& inv) {
            return inv.due_on < std::chrono::floor<std::chrono::sys_days>(std::chrono::system_clock::now());
        });
        assert(std::distance(overdue.begin(), overdue.end()) >= 1);
    }

    {
        const auto summary = service.total_by_client(1);
        assert(summary.total >= summary.subtotal);
    }

    {
        const auto invoice_opt = service.get_invoice(1);
        assert(invoice_opt.has_value());
        const auto formatted = service.format_invoice(*invoice_opt);
        assert(!formatted.empty());
    }

    return 0;
}
