#pragma once

#include "acp/client/session_state.hpp"
#include "acp/schema/types.hpp"

#include <cstdint>
#include <optional>
#include <variant>

namespace acp::client {

/// Um turno começou (`prompt()` enviado).
struct TurnStarted {
    std::uint64_t generation = 0;
};

/// O cliente pediu cancelamento do turno (`PromptHandle::cancel()`).
struct CancelRequested {
    std::uint64_t generation = 0;
};

/// O turno terminou: resposta do agente (`stop_reason`) ou falha local (vazio).
struct TurnEnded {
    std::uint64_t generation = 0;
    std::optional<schema::StopReason> stop_reason;
};

/// O que muda o estado sem vir do fio (seção 7.4).
using LocalEvent = std::variant<TurnStarted, CancelRequested, TurnEnded>;

/// Aplica um update do agente. Função pura: não depende de `Peer`, relógio nem interface, e a
/// mesma entrada produz a mesma saída (REQ-ACP-16).
[[nodiscard]] SessionState apply(SessionState state, const schema::SessionUpdate& update);

/// Aplica um evento local. Função pura (REQ-ACP-16).
[[nodiscard]] SessionState apply(SessionState state, const LocalEvent& event);

/// Concatena `block` ao fim de `content`, juntando textos consecutivos.
void append_content(std::vector<schema::ContentBlock>& content, const schema::ContentBlock& block);

} // namespace acp::client
