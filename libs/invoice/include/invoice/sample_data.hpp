#pragma once

#include "entities.hpp"

#include <array>
#include <chrono>
#include <string_view>
#include <vector>

namespace invoice::sample
{
    [[nodiscard]] inline auto clients() -> std::array<Client, 3>
    {
        return {
            Client{1, "Acme Industries", "Marie Curie", "marie.curie@acme.example", "+33 1 42 68 53 00", "42 rue du Progrès, Paris"},
            Client{2, "Globex", "Isaac Newton", "i.newton@globex.example", "+44 20 7946 0532", "221B Baker Street, London"},
            Client{3, "Innotech", "Ada Lovelace", "ada@innotech.example", "+1 415 555 0101", "500 Market Street, San Francisco"}
        };
    }

    [[nodiscard]] inline auto products() -> std::array<Product, 4>
    {
        return {
            Product{1, "Abonnement SaaS", "Abonnement mensuel à la plateforme", 149.0, 0.2},
            Product{2, "Installation sur site", "Installation et configuration initiale", 1200.0, 0.2},
            Product{3, "Support Premium", "Support 24/7 avec SLA de 2h", 599.0, 0.2},
            Product{4, "Formation", "Formation des utilisateurs finaux", 399.0, 0.1}
        };
    }

    [[nodiscard]] inline auto invoice_lines_for(id_t client_id) -> std::vector<InvoiceLine>
    {
        using namespace std::chrono;
        switch (client_id)
        {
        case 1:
            return {
                InvoiceLine{1, "Abonnement - avril", 149.0, 1, 0.2},
                InvoiceLine{3, "Support Premium", 599.0, 1, 0.2}
            };
        case 2:
            return {
                InvoiceLine{2, "Installation", 1200.0, 1, 0.2},
                InvoiceLine{4, "Formation avancée", 399.0, 2, 0.1}
            };
        default:
            return {
                InvoiceLine{1, "Abonnement - avril", 149.0, 10, 0.2},
                InvoiceLine{3, "Support Premium", 599.0, 1, 0.2},
                InvoiceLine{4, "Formation", 399.0, 1, 0.1}
            };
        }
    }

    template <repository Repository>
    inline void load_into(Repository& repo)
    {
        using namespace std::chrono;

        for (auto client : clients())
        {
            repo.upsert_client(std::move(client));
        }
        for (auto product : products())
        {
            repo.upsert_product(std::move(product));
        }

        const auto today = floor<days>(system_clock::now());
        repo.upsert_invoice(Invoice{
            .id = 1,
            .client_id = 1,
            .issued_on = today - days{15},
            .due_on = today + days{15},
            .reference = "FAC-2021-001",
            .lines = invoice_lines_for(1),
            .notes = "Merci pour votre confiance !"
        });

        repo.upsert_invoice(Invoice{
            .id = 2,
            .client_id = 2,
            .issued_on = today - days{30},
            .due_on = today - days{2},
            .reference = "FAC-2021-002",
            .lines = invoice_lines_for(2),
            .notes = std::nullopt
        });

        repo.upsert_invoice(Invoice{
            .id = 3,
            .client_id = 3,
            .issued_on = today - days{2},
            .due_on = today + days{28},
            .reference = "FAC-2021-003",
            .lines = invoice_lines_for(3),
            .notes = "Remise fidélité appliquée (-5%)"
        });
    }
} // namespace invoice::sample
