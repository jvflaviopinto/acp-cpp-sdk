// Cliente: conecta, abre uma sessão e envia um prompt.
#include <acp/acp.hpp>

#include <cstdio>
#include <memory>
#include <optional>
#include <utility>

int main() {
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;

    acp::client::Handlers handlers;
    handlers.request_permission = [](acp::schema::RequestPermissionRequest,
                                     acp::client::PermissionResponder responder) {
        responder.cancel(); // política do host: nada é autorizado aqui
    };
    acp::client::Options options;
    options.executor = stdio.executor();
    acp::client::Connector connector{std::move(transport), std::move(handlers), std::move(options)};

    std::optional<acp::client::Connection> connection;
    std::optional<acp::client::Session> session;
    connector.initialize({.name = "my-client", .version = "1.0"}, [&](auto result) {
        if (!result) {
            return;
        }
        connection.emplace(std::move(*result));
        acp::schema::NewSessionRequest request{};
        request.cwd = "/tmp";
        connection->new_session(request, [&](auto opened) {
            if (!opened) {
                return;
            }
            session.emplace(std::move(*opened));
            session->on_update(
                [](const acp::schema::SessionUpdate&, const acp::client::SessionState& state) {
                    std::fprintf(stderr, "timeline: %zu entradas\n", state.timeline.size());
                });
            session->prompt({acp::text("Olá!")}, [&](auto response) {
                if (response) {
                    std::fprintf(stderr, "fim do turno\n");
                }
                connection->close();
            });
        });
    });
    return stdio.run_blocking().has_value() ? 0 : 1;
}
