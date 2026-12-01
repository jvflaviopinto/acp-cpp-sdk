#pragma once

#include "acp/agent/connection.hpp"
#include "acp/agent/handlers.hpp"
#include "acp/core/callback.hpp"
#include "acp/transport/transport.hpp"

#include <memory>

namespace acp::agent {

/// Lado agente de uma conexão ACP (seção 7.3). Move-only; destruir equivale a `close()`.
///
/// `start()` passa a atender o cliente: o SDK responde `initialize` com a versão 1 e as
/// capabilities calculadas, e encaminha as demais requisições aos handlers.
class Connector {
public:
    Connector(std::unique_ptr<transport::Transport> transport, Handlers handlers, Options options);
    Connector(const Connector&) = delete;
    Connector& operator=(const Connector&) = delete;
    Connector(Connector&&) noexcept = default;
    Connector& operator=(Connector&& other) noexcept;
    ~Connector();

    /// Capabilities que serão anunciadas (REQ-ACP-15).
    [[nodiscard]] const schema::AgentCapabilities& capabilities() const noexcept;

    /// Passa a atender o cliente.
    void start();

    /// Handle para chamar o cliente; vale enquanto o `Connector` existir.
    [[nodiscard]] Connection connection() const noexcept;

    /// O `Peer`, para métodos de extensão (REQ-ACP-11).
    [[nodiscard]] rpc::Peer& peer() noexcept;

    void on_closed(core::Callback<void(core::Error)> fn);
    void close() noexcept;
    [[nodiscard]] bool is_open() const noexcept;

private:
    std::shared_ptr<detail::AgentState> state_;
};

} // namespace acp::agent
