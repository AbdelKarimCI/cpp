#include "invoice/repository.hpp"

#include <algorithm>
#include <ranges>
#include <optional>

namespace invoice
{
    namespace
    {
        template <typename T>
        [[nodiscard]] auto values_of(const std::unordered_map<id_t, T>& map) -> std::vector<T>
        {
            auto extract = map | std::views::values;
            return std::vector<T>(extract.begin(), extract.end());
        }
    } // namespace

    void InMemoryRepository::upsert_client(Client client)
    {
        std::unique_lock lock{mutex_};
        clients_.insert_or_assign(client.id, std::move(client));
    }

    void InMemoryRepository::remove_client(id_t id)
    {
        std::unique_lock lock{mutex_};
        clients_.erase(id);
    }

    auto InMemoryRepository::clients() const -> std::vector<Client>
    {
        std::shared_lock lock{mutex_};
        return values_of(clients_);
    }

    void InMemoryRepository::upsert_product(Product product)
    {
        std::unique_lock lock{mutex_};
        products_.insert_or_assign(product.id, std::move(product));
    }

    void InMemoryRepository::remove_product(id_t id)
    {
        std::unique_lock lock{mutex_};
        products_.erase(id);
    }

    auto InMemoryRepository::products() const -> std::vector<Product>
    {
        std::shared_lock lock{mutex_};
        return values_of(products_);
    }

    void InMemoryRepository::upsert_invoice(Invoice invoice)
    {
        std::unique_lock lock{mutex_};
        invoices_.insert_or_assign(invoice.id, std::move(invoice));
    }

    void InMemoryRepository::remove_invoice(id_t id)
    {
        std::unique_lock lock{mutex_};
        invoices_.erase(id);
    }

    auto InMemoryRepository::invoices() const -> std::vector<Invoice>
    {
        std::shared_lock lock{mutex_};
        return values_of(invoices_);
    }

    auto InMemoryRepository::get_client(id_t id) const -> std::optional<Client>
    {
        std::shared_lock lock{mutex_};
        if (auto it = clients_.find(id); it != clients_.end())
        {
            return it->second;
        }
        return std::nullopt;
    }

    auto InMemoryRepository::get_product(id_t id) const -> std::optional<Product>
    {
        std::shared_lock lock{mutex_};
        if (auto it = products_.find(id); it != products_.end())
        {
            return it->second;
        }
        return std::nullopt;
    }

    auto InMemoryRepository::get_invoice(id_t id) const -> std::optional<Invoice>
    {
        std::shared_lock lock{mutex_};
        if (auto it = invoices_.find(id); it != invoices_.end())
        {
            return it->second;
        }
        return std::nullopt;
    }
} // namespace invoice
