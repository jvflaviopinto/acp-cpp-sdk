#pragma once

#include "acp/agent/connection.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/schema/schema.hpp"

#include <memory>

namespace acp::agent {

namespace detail {
struct PromptCore;
} // namespace detail

/// Contexto de um turno `session/prompt` no agente (REQ-ACP-13). Move-only.
///
/// Concluir com `finish` responde o prompt. Se o turno foi cancelado — por `session/cancel` ou
/// `$/cancel_request` — e o handler rejeitar ou abandonar o contexto, o SDK responde com
/// `stopReason` igual a `cancelled` (REQ-ACP-14). Abandonar sem cancelamento responde `-32603`.
class PromptContext {
public:
    PromptContext() = default;
    explicit PromptContext(std::shared_ptr<detail::PromptCore> core) noexcept;
    PromptContext(const PromptContext&) = delete;
    PromptContext& operator=(const PromptContext&) = delete;
    PromptContext(PromptContext&&) noexcept = default;
    PromptContext& operator=(PromptContext&& other) noexcept;
    ~PromptContext();

    [[nodiscard]] const schema::SessionId& session_id() const noexcept;

    /// Envia `session/update` desta sessão.
    [[nodiscard]] core::Result<void> update(schema::SessionUpdate update);

    /// Pede permissão ao cliente para esta sessão; `session_id` é preenchido.
    rpc::CallHandle
    request_permission(schema::RequestPermissionRequest request,
                       core::Callback<void(core::Result<schema::RequestPermissionResponse>)> done);

    /// Verdadeiro depois de `session/cancel` ou `$/cancel_request` deste turno.
    [[nodiscard]] bool cancelled() const noexcept;

    /// `fn` roda quando o turno for cancelado; se já foi, roda pelo executor.
    void on_cancel(core::Callback<void()> fn);

    /// Responde o prompt.
    void finish(schema::StopReason stop_reason);
    void finish(schema::PromptResponse response);

    /// Responde com erro; depois de cancelado, responde `cancelled` (REQ-ACP-14).
    void reject(rpc::RpcError error);

    [[nodiscard]] bool completed() const noexcept;

    /// Handle para chamar o cliente.
    [[nodiscard]] Connection connection() const noexcept;

private:
    std::shared_ptr<detail::PromptCore> core_;
};

} // namespace acp::agent
