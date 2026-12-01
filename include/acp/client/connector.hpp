#pragma once

#include "acp/client/connection.hpp"
#include "acp/client/handlers.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/schema/schema.hpp"
#include "acp/transport/transport.hpp"

#include <memory>

namespace acp::client {

/// Conexão de cliente ainda não inicializada (padrão P7). Move-only.
///
/// `initialize` entrega a `Connection`. Destruir o `Connector` antes de chamar `initialize` fecha
/// o transporte.
class Connector {
public:
    Connector(std::unique_ptr<transport::Transport> transport, Handlers handlers, Options options);
    Connector(const Connector&) = delete;
    Connector& operator=(const Connector&) = delete;
    Connector(Connector&&) noexcept = default;
    Connector& operator=(Connector&& other) noexcept;
    ~Connector();

    /// Capabilities que serão anunciadas (REQ-ACP-2).
    [[nodiscard]] const schema::ClientCapabilities& capabilities() const noexcept;

    /// Inicia o transporte e envia `initialize` com a versão 1 (REQ-ACP-1). Se o agente
    /// responder com versão não suportada, a conexão fecha e `done` recebe `unsupported`.
    /// Chamar de novo conclui com `invalid_state`.
    void initialize(schema::Implementation client_info,
                    core::Callback<void(core::Result<Connection>)> done);

    /// Fecha o transporte; um `initialize` pendente conclui com `closed`. Idempotente.
    void close() noexcept;

private:
    std::shared_ptr<detail::ClientState> state_;
    bool started_ = false;
};

} // namespace acp::client
