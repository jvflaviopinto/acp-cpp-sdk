#pragma once

#include "acp/core/callback.hpp"
#include "acp/core/limits.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/rpc/tracer.hpp"
#include "acp/schema/schema.hpp"

#include <memory>

namespace acp::client {

namespace detail {
struct PermissionCore;
} // namespace detail

/// Token de resposta a `session/request_permission` (REQ-ACP-9, padrão P6). Move-only.
///
/// Abandonar equivale a `cancel()`: nada é autorizado por omissão (ADR-0012). Só a primeira
/// conclusão tem efeito. Deve ser usado no contexto serializado da conexão.
class PermissionResponder {
public:
    PermissionResponder() = default;
    explicit PermissionResponder(std::shared_ptr<detail::PermissionCore> core) noexcept;
    PermissionResponder(const PermissionResponder&) = delete;
    PermissionResponder& operator=(const PermissionResponder&) = delete;
    PermissionResponder(PermissionResponder&&) noexcept = default;
    PermissionResponder& operator=(PermissionResponder&& other) noexcept;
    /// Responde `cancelled` se ainda não houve resposta.
    ~PermissionResponder();

    /// Responde com a opção escolhida.
    void select(schema::PermissionOptionId option);

    /// Responde `cancelled`.
    void cancel();

    /// `fn` roda, pelo executor, quando o pedido for cancelado: por `$/cancel_request` do agente
    /// ou por `PromptHandle::cancel()`. Serve para a interface fechar o diálogo.
    void on_cancel(core::Callback<void()> fn);

    /// Verdadeiro depois da primeira resposta.
    [[nodiscard]] bool completed() const noexcept;

private:
    std::shared_ptr<detail::PermissionCore> core_;
};

/// Callbacks do cliente para os métodos que o agente chama. Handler presente equivale a
/// capability anunciada (REQ-ACP-2, ADR-0009). Anunciar não autoriza: a política é do host
/// (REQ-ACP-10). Todos rodam pelo executor da conexão.
struct Handlers {
    core::Callback<void(schema::RequestPermissionRequest, PermissionResponder)> request_permission;

    /// `fs.readTextFile`.
    core::Callback<void(schema::ReadTextFileRequest, rpc::Responder<schema::ReadTextFileResponse>)>
        read_text_file;
    /// `fs.writeTextFile`.
    core::Callback<void(schema::WriteTextFileRequest,
                        rpc::Responder<schema::WriteTextFileResponse>)>
        write_text_file;

    /// `terminal` é anunciado só com os cinco handlers de terminal presentes.
    core::Callback<void(schema::CreateTerminalRequest,
                        rpc::Responder<schema::CreateTerminalResponse>)>
        terminal_create;
    core::Callback<void(schema::TerminalOutputRequest,
                        rpc::Responder<schema::TerminalOutputResponse>)>
        terminal_output;
    core::Callback<void(schema::ReleaseTerminalRequest,
                        rpc::Responder<schema::ReleaseTerminalResponse>)>
        terminal_release;
    core::Callback<void(schema::WaitForTerminalExitRequest,
                        rpc::Responder<schema::WaitForTerminalExitResponse>)>
        terminal_wait_for_exit;
    core::Callback<void(schema::KillTerminalRequest, rpc::Responder<schema::KillTerminalResponse>)>
        terminal_kill;

    /// `elicitation` (modos form e url). `$/cancel_request` chega por `Responder::on_cancel`.
    core::Callback<void(schema::CreateElicitationRequest,
                        rpc::Responder<schema::CreateElicitationResponse>)>
        elicitation_create;
    core::Callback<void(schema::CompleteElicitationNotification)> elicitation_complete;

    /// Updates de sessões que este cliente não criou, como as de subagentes (REQ-ACP-4).
    core::Callback<void(schema::SessionNotification)> unrouted_update;
};

/// Configuração de uma conexão de cliente.
struct Options {
    /// Contexto serializado. Obrigatório.
    core::Executor executor;
    core::Limits limits;
    /// Agentes reais escrevem logs em stdout; o cliente tolera por padrão (REQ-TRN-8).
    rpc::StrayLinePolicy stray_line_policy = rpc::StrayLinePolicy::ignore;
    rpc::Tracer tracer;
    bool trace_content = false;
    /// Capabilities que não derivam de handlers, como `plan`, `subagents` e `session`. `fs`,
    /// `terminal` e `elicitation` são sempre calculadas a partir dos handlers.
    schema::ClientCapabilities extra_capabilities;
};

/// Capabilities anunciadas para `handlers` e `extra` (REQ-ACP-2).
[[nodiscard]] schema::ClientCapabilities
derive_capabilities(const Handlers& handlers, const schema::ClientCapabilities& extra);

} // namespace acp::client
