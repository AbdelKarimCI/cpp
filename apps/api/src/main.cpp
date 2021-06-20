#include "invoice/sample_data.hpp"
#include "invoice/service.hpp"

#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <format>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;

namespace
{
    using namespace invoice;

    [[nodiscard]] std::string escape_json(std::string_view value)
    {
        std::string result;
        result.reserve(value.size() + 4);
        for (const auto ch : value)
        {
            switch (ch)
            {
            case '"':
                result += "\\\"";
                break;
            case '\\':
                result += "\\\\";
                break;
            case '\n':
                result += "\\n";
                break;
            case '\r':
                result += "\\r";
                break;
            case '\t':
                result += "\\t";
                break;
            default:
                result.push_back(ch);
                break;
            }
        }
        return result;
    }

    [[nodiscard]] std::string to_json(const Client& client)
    {
        return std::format(
            R"({{"id":{},"company":"{}","contact":"{}","email":"{}","phone":"{}","address":"{}"}})",
            client.id,
            escape_json(client.company),
            escape_json(client.contact),
            escape_json(client.email),
            escape_json(client.phone),
            escape_json(client.address));
    }

    [[nodiscard]] std::string to_json(const InvoiceLine& line)
    {
        return std::format(
            R"({{"productId":{},"description":"{}","unitPrice":{},"quantity":{},"taxRate":{},"totalWithTax":{}}})",
            line.product_id,
            escape_json(line.description),
            line.unit_price,
            line.quantity,
            line.tax_rate,
            line.total_with_tax());
    }

    [[nodiscard]] std::string to_json(const Invoice& invoice)
    {
        std::string lines_json = "[";
        for (std::size_t i = 0; i < invoice.lines.size(); ++i)
        {
            lines_json += to_json(invoice.lines[i]);
            if (i + 1 < invoice.lines.size())
            {
                lines_json += ',';
            }
        }
        lines_json += ']';

        return std::format(
            R"({{"id":{},"clientId":{},"reference":"{}","issuedOn":"{}","dueOn":"{}","subtotal":{},"taxes":{},"total":{},"notes":"{}","lines":{}}})",
            invoice.id,
            invoice.client_id,
            escape_json(invoice.reference),
            std::format("{:%Y-%m-%d}", invoice.issued_on),
            std::format("{:%Y-%m-%d}", invoice.due_on),
            invoice.total_before_tax(),
            invoice.total_tax(),
            invoice.total_with_tax(),
            escape_json(invoice.notes.value_or("")),
            lines_json);
    }

    template <typename Body, typename Allocator, typename Send>
    void handle_request(
        invoice::InMemoryRepository& repository,
        const http::request<Body, http::basic_fields<Allocator>>& req,
        Send&& send)
    {
        invoice::InvoiceService service{repository};

        const auto not_found = [&req](std::string_view target) {
            http::response<http::string_body> res{
                http::status::not_found, req.version()};
            res.set(http::field::server, "Invoice-API/1.0");
            res.set(http::field::content_type, "application/json");
            res.keep_alive(req.keep_alive());
            res.body() = std::format(
                R"({{"error":"{} not found","path":"{}"}})",
                target,
                req.target());
            res.prepare_payload();
            return res;
        };

        if (req.method() == http::verb::get && req.target() == "/health")
        {
            http::response<http::string_body> res{http::status::ok, req.version()};
            res.set(http::field::server, "Invoice-API/1.0");
            res.set(http::field::content_type, "application/json");
            res.keep_alive(req.keep_alive());
            res.body() = R"({"status":"ok"})";
            res.prepare_payload();
            return send(std::move(res));
        }

        const auto target = std::string{req.target()};
        if (req.method() == http::verb::get && target == "/api/clients")
        {
            const auto clients = service.clients();
            std::string payload = R"({"clients":[)";
            for (std::size_t i = 0; i < clients.size(); ++i)
            {
                payload += to_json(clients[i]);
                if (i + 1 < clients.size())
                {
                    payload += ',';
                }
            }
            payload += "]})";

            http::response<http::string_body> res{http::status::ok, req.version()};
            res.set(http::field::content_type, "application/json");
            res.set(http::field::server, "Invoice-API/1.0");
            res.keep_alive(req.keep_alive());
            res.body() = std::move(payload);
            res.prepare_payload();
            return send(std::move(res));
        }

        if (req.method() == http::verb::get && target.rfind("/api/clients/", 0) == 0)
        {
            const auto id_str = target.substr(std::string{"/api/clients/"}.size());
            id_t client_id{};
            if (auto [ptr, ec] = std::from_chars(id_str.data(), id_str.data() + id_str.size(), client_id);
                ec == std::errc{})
            {
                if (auto client = repository.get_client(client_id))
                {
                    http::response<http::string_body> res{http::status::ok, req.version()};
                    res.set(http::field::content_type, "application/json");
                    res.set(http::field::server, "Invoice-API/1.0");
                    res.keep_alive(req.keep_alive());
                    res.body() = std::format(R"({{"client":{}}})", to_json(*client));
                    res.prepare_payload();
                    return send(std::move(res));
                }
            }
            return send(not_found("Client"));
        }

        if (req.method() == http::verb::get && target == "/api/invoices")
        {
            const auto invoices = service.invoices();
            std::string payload = R"({"invoices":[)";
            for (std::size_t i = 0; i < invoices.size(); ++i)
            {
                payload += to_json(invoices[i]);
                if (i + 1 < invoices.size())
                {
                    payload += ',';
                }
            }
            payload += "]})";

            http::response<http::string_body> res{http::status::ok, req.version()};
            res.set(http::field::content_type, "application/json");
            res.set(http::field::server, "Invoice-API/1.0");
            res.keep_alive(req.keep_alive());
            res.body() = std::move(payload);
            res.prepare_payload();
            return send(std::move(res));
        }

        if (req.method() == http::verb::get && target.rfind("/api/invoices/", 0) == 0)
        {
            const auto id_str = target.substr(std::string{"/api/invoices/"}.size());
            id_t invoice_id{};
            if (auto [ptr, ec] = std::from_chars(id_str.data(), id_str.data() + id_str.size(), invoice_id);
                ec == std::errc{})
            {
                if (auto invoice = repository.get_invoice(invoice_id))
                {
                    http::response<http::string_body> res{http::status::ok, req.version()};
                    res.set(http::field::content_type, "application/json");
                    res.set(http::field::server, "Invoice-API/1.0");
                    res.keep_alive(req.keep_alive());
                    res.body() = std::format(R"({{"invoice":{}}})", to_json(*invoice));
                    res.prepare_payload();
                    return send(std::move(res));
                }
            }
            return send(not_found("Invoice"));
        }

        http::response<http::string_body> res{http::status::bad_request, req.version()};
        res.set(http::field::server, "Invoice-API/1.0");
        res.set(http::field::content_type, "application/json");
        res.body() = R"({"error":"Unsupported request"})";
        res.keep_alive(false);
        res.prepare_payload();
        return send(std::move(res));
    }

    void fail(beast::error_code ec, const char* what)
    {
        std::cerr << what << ": " << ec.message() << "\n";
    }

    struct send_lambda
    {
        tcp::socket& socket;
        bool& close;
        beast::error_code& ec;

        template <typename Body, typename Fields>
        void operator()(http::response<Body, Fields>&& msg) const
        {
            close = msg.need_eof();
            http::serializer<false, Body, Fields> sr{msg};
            http::write(socket, sr, ec);
        }
    };

    void do_session(tcp::socket socket, invoice::InMemoryRepository& repository)
    {
        bool close = false;
        beast::error_code ec;

        beast::flat_buffer buffer;
        while (!close)
        {
            http::request<http::string_body> req;
            http::read(socket, buffer, req, ec);
            if (ec == http::error::end_of_stream)
            {
                break;
            }
            if (ec)
            {
                fail(ec, "read");
                return;
            }

            send_lambda lambda{socket, close, ec};
            handle_request(repository, req, lambda);
            if (ec)
            {
                fail(ec, "write");
                return;
            }
        }

        socket.shutdown(tcp::socket::shutdown_send, ec);
    }
} // namespace

int main(int argc, char* argv[])
{
    try
    {
        const auto address = net::ip::make_address("0.0.0.0");
        const unsigned short port = argc > 1 ? static_cast<unsigned short>(std::stoi(argv[1])) : 8080;
        const auto threads = std::max(1u, std::thread::hardware_concurrency());

        invoice::InMemoryRepository repository;
        invoice::sample::load_into(repository);

        net::io_context ioc{static_cast<int>(threads)};
        tcp::acceptor acceptor{ioc, {address, port}};

        std::cout << std::format("Invoice API listening on http://{}:{}\n", address.to_string(), port);
        std::cout << "Endpoints:\n"
                  << "  GET /health\n"
                  << "  GET /api/clients\n"
                  << "  GET /api/clients/{id}\n"
                  << "  GET /api/invoices\n"
                  << "  GET /api/invoices/{id}\n\n";

        std::vector<std::thread> workers;
        workers.reserve(threads);
        for (auto i = 0u; i < threads; ++i)
        {
            workers.emplace_back([&ioc] { ioc.run(); });
        }

        for (;;)
        {
            tcp::socket socket{ioc};
            acceptor.accept(socket);
            net::post(
                ioc,
                [socket = std::move(socket), &repository]() mutable {
                    do_session(std::move(socket), repository);
                });
        }
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Fatal error: " << ex.what() << "\n";
        return 1;
    }
}
