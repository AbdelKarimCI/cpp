#include "invoice/sample_data.hpp"
#include "invoice/service.hpp"

#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>

#include <algorithm>
#include <chrono>
#include <format>
#include <iostream>
#include <numeric>
#include <sstream>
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

    std::string render_dashboard(invoice::InvoiceService<invoice::InMemoryRepository>& service)
    {
        const auto totals = [&] {
            std::ostringstream oss;
            for (const auto& client : service.clients())
            {
                const auto summary = service.total_by_client(client.id);
                oss << std::format(
                    "<tr><td>{}</td><td>{:.2f}</td><td>{:.2f}</td><td>{:.2f}</td></tr>",
                    client.company,
                    summary.subtotal,
                    summary.taxes,
                    summary.total);
            }
            return oss.str();
        }();

        const auto invoices_rows = [&] {
            std::ostringstream oss;
            for (const auto& invoice : service.invoices())
            {
                const auto client = service.get_client(invoice.client_id);
                const auto client_name = client ? client->company : std::string{"Client inconnu"};
                oss << std::format(
                    "<tr><td>{}</td><td>{}</td><td>{:%d/%m/%Y}</td><td>{:%d/%m/%Y}</td><td>{:.2f}</td></tr>",
                    invoice.id,
                    client,
                    invoice.issued_on,
                    invoice.due_on,
                    invoice.total_with_tax());
            }
            return oss.str();
        }();

        const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());

        return std::format(
            R"(<!DOCTYPE html>
<html lang="fr">
  <head>
    <meta charset="utf-8" />
    <title>Tableau de bord Facturation</title>
    <style>
      body {{ font-family: "Segoe UI", Roboto, sans-serif; background:#101820; color:#f5f5f5; margin:0; padding:2rem; }}
      h1 {{ margin-bottom: .5rem; }}
      section {{ margin-bottom: 2rem; }}
      table {{ width:100%; border-collapse: collapse; margin-top: 1rem; }}
      th, td {{ border: 1px solid #1f2d3d; padding: .75rem; text-align: left; }}
      th {{ background:#1f3b4d; }}
      tr:nth-child(even) {{ background: rgba(255,255,255,.04); }}
      .badge {{ background:#f4a261; color:#101820; padding:.2rem .6rem; border-radius:.4rem; font-size:.85rem; }}
      footer {{ margin-top:2rem; font-size:.85rem; color:#94a1b2; }}
    </style>
  </head>
  <body>
    <header>
      <h1>Tableau de bord Facturation</h1>
      <p class="badge">C++20 • Boost.Beast • Ranges</p>
    </header>
    <section>
      <h2>Revenus par client</h2>
      <table>
        <thead>
          <tr><th>Client</th><th>Sous-total HT</th><th>Taxes</th><th>Total TTC</th></tr>
        </thead>
        <tbody>
          {}
        </tbody>
      </table>
    </section>
    <section>
      <h2>Factures actives</h2>
      <table>
        <thead>
          <tr><th>#</th><th>Client</th><th>Émise le</th><th>Échéance</th><th>Total TTC</th></tr>
        </thead>
        <tbody>
          {}
        </tbody>
      </table>
    </section>
    <footer>
      Généré le {:%d/%m/%Y %H:%M:%S} depuis une application web C++20.
    </footer>
  </body>
</html>)",
            totals,
            invoices_rows,
            now);
    }

    struct session_sender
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

    template <typename Body, typename Allocator, typename Send>
    void handle_request(
        invoice::InMemoryRepository& repository,
        const http::request<Body, http::basic_fields<Allocator>>& req,
        Send&& send)
    {
        invoice::InvoiceService service{repository};

        if (req.method() == http::verb::get && (req.target() == "/" || req.target() == "/index.html"))
        {
            auto html = render_dashboard(service);
            http::response<http::string_body> res{http::status::ok, req.version()};
            res.set(http::field::server, "Invoice-Web/1.0");
            res.set(http::field::content_type, "text/html; charset=utf-8");
            res.keep_alive(req.keep_alive());
            res.body() = std::move(html);
            res.prepare_payload();
            return send(std::move(res));
        }

        if (req.method() == http::verb::get && req.target() == "/styles.css")
        {
            http::response<http::string_body> res{http::status::ok, req.version()};
            res.set(http::field::content_type, "text/css");
            res.set(http::field::server, "Invoice-Web/1.0");
            res.body() = "body{font-family:sans-serif;}";
            res.prepare_payload();
            return send(std::move(res));
        }

        http::response<http::string_body> res{http::status::not_found, req.version()};
        res.set(http::field::content_type, "text/plain");
        res.set(http::field::server, "Invoice-Web/1.0");
        res.body() = "Page introuvable";
        res.keep_alive(false);
        res.prepare_payload();
        return send(std::move(res));
    }

    void fail(beast::error_code ec, const char* what)
    {
        std::cerr << what << ": " << ec.message() << "\n";
    }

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

            session_sender sender{socket, close, ec};
            handle_request(repository, req, sender);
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
        const unsigned short port = argc > 1 ? static_cast<unsigned short>(std::stoi(argv[1])) : 8081;
        const auto threads = std::max(1u, std::thread::hardware_concurrency());

        invoice::InMemoryRepository repository;
        invoice::sample::load_into(repository);

        net::io_context ioc{static_cast<int>(threads)};
        tcp::acceptor acceptor{ioc, {address, port}};

        std::cout << std::format("Tableau de bord disponible sur http://{}:{}\n", address.to_string(), port);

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
            net::post(ioc, [socket = std::move(socket), &repository]() mutable {
                do_session(std::move(socket), repository);
            });
        }
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Erreur fatale: " << ex.what() << "\n";
        return 1;
    }
}
