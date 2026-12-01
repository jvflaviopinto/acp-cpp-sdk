#pragma once

#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/rpc/call_handle.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/schema/schema.hpp"

#include <memory>
#include <optional>

namespace acp::agent {

namespace detail {
class AgentState;
} // namespace detail

/// Handle para o agente chamar o cliente. Copiável e barato; não mantém a conexão viva.
///
/// Métodos que dependem de capability não anunciada pelo cliente concluem com `unsupported` sem
/// enviar bytes. Depois do fechamento, concluem com `closed`. Uso no contexto serializado.
class Connection {
public:
    Connection() = default;
    explicit Connection(std::weak_ptr<detail::AgentState> state) noexcept;

    /// Capabilities anunciadas pelo cliente; vazias antes de `initialize`.
    [[nodiscard]] schema::ClientCapabilities client_capabilities() const;
    [[nodiscard]] std::optional<schema::Implementation> client_info() const;
    [[nodiscard]] bool initialized() const noexcept;

    /// Envia `session/update`.
    [[nodiscard]] core::Result<void> update(schema::SessionNotification notification);

    /// `session/request_permission`.
    rpc::CallHandle
    request_permission(schema::RequestPermissionRequest request,
                       core::Callback<void(core::Result<schema::RequestPermissionResponse>)> done);
    /// Exige `fs.readTextFile`.
    void read_text_file(schema::ReadTextFileRequest request,
                        core::Callback<void(core::Result<schema::ReadTextFileResponse>)> done);
    /// Exige `fs.writeTextFile`.
    void write_text_file(schema::WriteTextFileRequest request,
                         core::Callback<void(core::Result<schema::WriteTextFileResponse>)> done);
    /// Os métodos de terminal exigem `terminal`.
    void create_terminal(schema::CreateTerminalRequest request,
                         core::Callback<void(core::Result<schema::CreateTerminalResponse>)> done);
    void terminal_output(schema::TerminalOutputRequest request,
                         core::Callback<void(core::Result<schema::TerminalOutputResponse>)> done);
    void wait_for_terminal_exit(
        schema::WaitForTerminalExitRequest request,
        core::Callback<void(core::Result<schema::WaitForTerminalExitResponse>)> done);
    void kill_terminal(schema::KillTerminalRequest request,
                       core::Callback<void(core::Result<schema::KillTerminalResponse>)> done);
    void release_terminal(schema::ReleaseTerminalRequest request,
                          core::Callback<void(core::Result<schema::ReleaseTerminalResponse>)> done);
    /// Exige `elicitation`.
    rpc::CallHandle
    create_elicitation(schema::CreateElicitationRequest request,
                       core::Callback<void(core::Result<schema::CreateElicitationResponse>)> done);
    /// Exige `elicitation`.
    [[nodiscard]] core::Result<void>
    complete_elicitation(schema::CompleteElicitationNotification notification);

    /// O `Peer`, para métodos de extensão (REQ-ACP-11); nulo depois do fechamento.
    [[nodiscard]] rpc::Peer* peer() const noexcept;

private:
    std::weak_ptr<detail::AgentState> state_;
};

} // namespace acp::agent
