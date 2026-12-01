#pragma once

#include "acp/client/session.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/schema/schema.hpp"

#include <memory>
#include <vector>

namespace acp::client {

namespace detail {
class ClientState;
} // namespace detail

/// Conexão de cliente já inicializada (padrão P7). Move-only; destruir equivale a `close()`.
///
/// Todas as chamadas ocorrem no contexto serializado; callbacks rodam pelo executor. Métodos que
/// dependem de capability não anunciada pelo agente concluem com `unsupported` sem enviar bytes
/// (REQ-ACP-3).
class Connection {
public:
    explicit Connection(std::shared_ptr<detail::ClientState> state) noexcept;
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
    Connection(Connection&&) noexcept = default;
    Connection& operator=(Connection&& other) noexcept;
    ~Connection();

    [[nodiscard]] const schema::AgentCapabilities& agent_capabilities() const noexcept;
    [[nodiscard]] schema::ProtocolVersion protocol_version() const noexcept;
    [[nodiscard]] const std::vector<schema::AuthMethod>& auth_methods() const noexcept;
    /// Vazio se o agente não informou.
    [[nodiscard]] const std::optional<schema::Implementation>& agent_info() const noexcept;

    void authenticate(schema::AuthMethodId method, core::Callback<void(core::Result<void>)> done);
    /// Exige `auth.logout`.
    void logout(core::Callback<void(core::Result<void>)> done);

    void new_session(schema::NewSessionRequest request,
                     core::Callback<void(core::Result<Session>)> done);
    /// Exige `loadSession`. Os updates de reprodução do histórico chegam à sessão retornada.
    void load_session(schema::LoadSessionRequest request,
                      core::Callback<void(core::Result<Session>)> done);
    /// Exige `sessionCapabilities.resume`.
    void resume_session(schema::ResumeSessionRequest request,
                        core::Callback<void(core::Result<Session>)> done);
    /// Exige `sessionCapabilities.list`.
    void list_sessions(schema::ListSessionsRequest request,
                       core::Callback<void(core::Result<schema::ListSessionsResponse>)> done);
    /// Exige `sessionCapabilities.close`.
    void close_session(schema::SessionId session, core::Callback<void(core::Result<void>)> done);
    /// Exige `sessionCapabilities.delete`.
    void delete_session(schema::SessionId session, core::Callback<void(core::Result<void>)> done);

    /// O `Peer` da conexão, para métodos de extensão iniciados por `_` (REQ-ACP-11).
    [[nodiscard]] rpc::Peer& peer() noexcept;

    /// Chamado uma vez quando a conexão fecha.
    void on_closed(core::Callback<void(core::Error)> fn);
    void close() noexcept;
    [[nodiscard]] bool is_open() const noexcept;

private:
    std::shared_ptr<detail::ClientState> state_;
};

} // namespace acp::client
