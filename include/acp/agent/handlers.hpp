#pragma once

#include "acp/agent/prompt_context.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/limits.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/rpc/tracer.hpp"
#include "acp/schema/schema.hpp"

#include <utility>
#include <vector>

namespace acp::agent {

/// Token de resposta de um handler do agente: um `rpc::Responder<R>` que avisa o SDK do resultado,
/// para ele acompanhar as sessões abertas. Move-only, com a mesma semântica do `Responder`
/// (REQ-RPC-6).
template <class R>
class Reply {
public:
    Reply() = default;
    Reply(rpc::Responder<R> responder, core::Callback<void(const R&)> on_resolve) noexcept
        : responder_(std::move(responder)), on_resolve_(std::move(on_resolve)) {}

    void resolve(const R& result) {
        if (responder_.completed()) {
            return;
        }
        if (on_resolve_) {
            on_resolve_(result);
        }
        responder_.resolve(result);
    }
    void reject(rpc::RpcError error) { responder_.reject(std::move(error)); }
    [[nodiscard]] bool cancel_requested() const noexcept { return responder_.cancel_requested(); }
    void on_cancel(core::Callback<void()> fn) { responder_.on_cancel(std::move(fn)); }
    [[nodiscard]] bool completed() const noexcept { return responder_.completed(); }

private:
    rpc::Responder<R> responder_;
    core::Callback<void(const R&)> on_resolve_;
};

/// Callbacks do agente, um por método (seção 7.3). Handler presente equivale a capability
/// anunciada (REQ-ACP-15). `initialize` e `session/cancel` são tratados pelo SDK. Antes de
/// `initialize`, nenhuma requisição chega aos handlers (REQ-ACP-12); requisição com sessão
/// desconhecida recebe `-32002` sem chegar ao handler.
struct Handlers {
    /// Obrigatório.
    core::Callback<void(schema::NewSessionRequest, Reply<schema::NewSessionResponse>)> new_session;
    /// Obrigatório.
    core::Callback<void(schema::PromptRequest, PromptContext)> prompt;

    core::Callback<void(schema::AuthenticateRequest, Reply<schema::AuthenticateResponse>)>
        authenticate;
    /// `auth.logout`.
    core::Callback<void(schema::LogoutRequest, Reply<schema::LogoutResponse>)> logout;
    /// `loadSession`.
    core::Callback<void(schema::LoadSessionRequest, Reply<schema::LoadSessionResponse>)>
        load_session;
    /// `sessionCapabilities.list`.
    core::Callback<void(schema::ListSessionsRequest, Reply<schema::ListSessionsResponse>)>
        list_sessions;
    /// `sessionCapabilities.resume`.
    core::Callback<void(schema::ResumeSessionRequest, Reply<schema::ResumeSessionResponse>)>
        resume_session;
    /// `sessionCapabilities.close`.
    core::Callback<void(schema::CloseSessionRequest, Reply<schema::CloseSessionResponse>)>
        close_session;
    /// `sessionCapabilities.delete`.
    core::Callback<void(schema::DeleteSessionRequest, Reply<schema::DeleteSessionResponse>)>
        delete_session;
    core::Callback<void(schema::SetSessionModeRequest, Reply<schema::SetSessionModeResponse>)>
        set_mode;
    core::Callback<void(schema::SetSessionConfigOptionRequest,
                        Reply<schema::SetSessionConfigOptionResponse>)>
        set_config_option;

    /// Chamado depois que `initialize` é respondido, com o pedido do cliente.
    core::Callback<void(const schema::InitializeRequest&)> initialized;
};

/// Configuração de uma conexão de agente.
struct Options {
    /// Contexto serializado. Obrigatório.
    core::Executor executor;
    core::Limits limits;
    rpc::StrayLinePolicy stray_line_policy = rpc::StrayLinePolicy::reply_parse_error;
    rpc::Tracer tracer;
    bool trace_content = false;
    schema::Implementation agent_info;
    std::vector<schema::AuthMethod> auth_methods;
    /// Capabilities que não derivam de handlers, como `promptCapabilities` e `mcpCapabilities`.
    /// `loadSession`, `sessionCapabilities` e `auth.logout` são calculadas dos handlers.
    schema::AgentCapabilities extra_capabilities;
};

/// Capabilities anunciadas para `handlers` e `extra` (REQ-ACP-15).
[[nodiscard]] schema::AgentCapabilities derive_capabilities(const Handlers& handlers,
                                                            const schema::AgentCapabilities& extra);

} // namespace acp::agent
