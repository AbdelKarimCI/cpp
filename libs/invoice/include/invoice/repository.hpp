#pragma once

#include "entities.hpp"

#include <concepts>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

namespace invoice
{
    template <typename Repo>
    concept repository = requires(Repo repo, const Repo& crepo, const Client& client, const Product& product, const Invoice& invoice, id_t id)
    {
        { repo.upsert_client(client) } -> std::same_as<void>;
        { repo.remove_client(id) } -> std::same_as<void>;
        { crepo.clients() } -> std::same_as<std::vector<Client>>;
        { crepo.get_client(id) } -> std::same_as<std::optional<Client>>;

        { repo.upsert_product(product) } -> std::same_as<void>;
        { repo.remove_product(id) } -> std::same_as<void>;
        { crepo.products() } -> std::same_as<std::vector<Product>>;
        { crepo.get_product(id) } -> std::same_as<std::optional<Product>>;

        { repo.upsert_invoice(invoice) } -> std::same_as<void>;
        { repo.remove_invoice(id) } -> std::same_as<void>;
        { crepo.invoices() } -> std::same_as<std::vector<Invoice>>;
        { crepo.get_invoice(id) } -> std::same_as<std::optional<Invoice>>;
    };

    class InMemoryRepository
    {
    public:
        void upsert_client(Client client);
        void remove_client(id_t id);
        [[nodiscard]] auto clients() const -> std::vector<Client>;

        void upsert_product(Product product);
        void remove_product(id_t id);
        [[nodiscard]] auto products() const -> std::vector<Product>;

        void upsert_invoice(Invoice invoice);
        void remove_invoice(id_t id);
        [[nodiscard]] auto invoices() const -> std::vector<Invoice>;

        [[nodiscard]] auto get_client(id_t id) const -> std::optional<Client>;
        [[nodiscard]] auto get_product(id_t id) const -> std::optional<Product>;
        [[nodiscard]] auto get_invoice(id_t id) const -> std::optional<Invoice>;

    private:
        mutable std::shared_mutex mutex_;
        std::unordered_map<id_t, Client> clients_;
        std::unordered_map<id_t, Product> products_;
        std::unordered_map<id_t, Invoice> invoices_;
    };
} // namespace invoice
