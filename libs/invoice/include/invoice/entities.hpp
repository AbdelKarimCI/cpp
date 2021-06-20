#pragma once

#include <chrono>
#include <compare>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace invoice
{
    using id_t = std::uint64_t;
    using days = std::chrono::sys_days;

    struct Client
    {
        id_t id{};
        std::string company;
        std::string contact;
        std::string email;
        std::string phone;
        std::string address;

        [[nodiscard]] constexpr auto operator<=>(const Client&) const noexcept = default;
    };

    struct Product
    {
        id_t id{};
        std::string name;
        std::string description;
        double unit_price{};
        double tax_rate{};

        [[nodiscard]] constexpr auto operator<=>(const Product&) const noexcept = default;
    };

    struct InvoiceLine
    {
        id_t product_id{};
        std::string description;
        double unit_price{};
        std::uint32_t quantity{};
        double tax_rate{};

        [[nodiscard]] constexpr auto total_before_tax() const noexcept -> double
        {
            return unit_price * static_cast<double>(quantity);
        }

        [[nodiscard]] constexpr auto total_tax() const noexcept -> double
        {
            return total_before_tax() * tax_rate;
        }

        [[nodiscard]] constexpr auto total_with_tax() const noexcept -> double
        {
            return total_before_tax() + total_tax();
        }

        [[nodiscard]] constexpr auto operator<=>(const InvoiceLine&) const noexcept = default;
    };

    struct Invoice
    {
        id_t id{};
        id_t client_id{};
        days issued_on{};
        days due_on{};
        std::string reference;
        std::vector<InvoiceLine> lines;
        std::optional<std::string> notes;

        [[nodiscard]] constexpr auto total_before_tax() const noexcept -> double
        {
            double total{};
            for (const auto& line : lines)
            {
                total += line.total_before_tax();
            }
            return total;
        }

        [[nodiscard]] constexpr auto total_tax() const noexcept -> double
        {
            double total{};
            for (const auto& line : lines)
            {
                total += line.total_tax();
            }
            return total;
        }

        [[nodiscard]] constexpr auto total_with_tax() const noexcept -> double
        {
            return total_before_tax() + total_tax();
        }

        [[nodiscard]] constexpr auto operator<=>(const Invoice&) const noexcept = default;
    };
} // namespace invoice
