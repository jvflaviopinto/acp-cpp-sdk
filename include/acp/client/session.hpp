#pragma once

#include "acp/client/session_state.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/schema/schema.hpp"

#include <cstdint>
#include <memory>
#include <vector>

namespace acp::client {

namespace detail {
class SessionCore;
} // namespace detail

/// Handle de um turno (padrão P14). Associado a um único turno: depois que ele termina, os
/// métodos não têm efeito, mesmo que outro turno tenha começado (REQ-ACP-7).
class PromptHandle {
public:
    PromptHandle() = default;
    PromptHandle(std::weak_ptr<detail::SessionCore> session, std::uint64_t generation) noexcept;

    /// Cancela o turno no v1 (REQ-ACP-6). Idempotente: envia `session/cancel`, conclui toda
    /// permissão pendente da sessão com `cancelled` e marca as tool calls não finalizadas como
    /// canceladas no estado local. Não conclui o callback do prompt: o desfecho é a resposta do
    /// agente, normalmente com `stopReason` igual a `cancelled`.
    void cancel();

    /// Verdadeiro enquanto o turno deste handle estiver ativo.
    [[nodiscard]] bool active() const noexcept;

    [[nodiscard]] std::uint64_t generation() const noexcept { return generation_; }

private:
    std::weak_ptr<detail::SessionCore> session_;
    std::uint64_t generation_ = 0;
};

/// Handle local de uma sessão. Move-only. Destruir não fecha a sessão remota; os updates dela
/// passam a ir para `Handlers::unrouted_update`.
class Session {
public:
    explicit Session(std::shared_ptr<detail::SessionCore> core) noexcept;
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
    Session(Session&&) noexcept = default;
    Session& operator=(Session&&) noexcept = default;
    ~Session() = default;

    [[nodiscard]] const schema::SessionId& id() const noexcept;

    /// Estado atual, derivado pelo reducer (seção 7.4).
    [[nodiscard]] const SessionState& state() const noexcept;

    /// `fn` roda, pelo executor, depois de cada update aplicado ao estado (REQ-ACP-4, 8).
    void on_update(core::Callback<void(const schema::SessionUpdate&, const SessionState&)> fn);

    /// Envia `session/prompt`. Com turno ativo, conclui com `invalid_state` (REQ-ACP-5).
    /// Imagem, áudio e recurso embutido sem a capability do agente concluem com `unsupported`
    /// sem enviar bytes (REQ-ACP-3).
    PromptHandle prompt(std::vector<schema::ContentBlock> content,
                        core::Callback<void(core::Result<schema::PromptResponse>)> done);

    /// `session/set_mode`.
    void set_mode(schema::SessionModeId mode, core::Callback<void(core::Result<void>)> done);

    /// `session/set_config_option`. O `session_id` de `request` é preenchido pela sessão.
    void set_config_option(
        schema::SetSessionConfigOptionRequest request,
        core::Callback<void(core::Result<schema::SetSessionConfigOptionResponse>)> done);

private:
    std::shared_ptr<detail::SessionCore> core_;
};

} // namespace acp::client
