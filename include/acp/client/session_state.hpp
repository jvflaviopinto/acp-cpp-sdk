#pragma once

#include "acp/core/raw_json.hpp"
#include "acp/schema/types.hpp"

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace acp::client {

/// Quem produziu uma mensagem da linha do tempo.
enum class MessageRole {
    user,          ///< `user_message_chunk`
    agent,         ///< `agent_message_chunk`
    agent_thought, ///< `agent_thought_chunk`
    session        ///< `session_message` e `session_message_chunk`
};

/// Mensagem montada a partir de chunks (REQ-ACP-17).
struct MessageEntry {
    MessageRole role = MessageRole::agent;
    std::optional<schema::MessageId> message_id;
    /// Blocos na ordem de chegada; textos consecutivos são concatenados.
    std::vector<schema::ContentBlock> content;

    friend bool operator==(const MessageEntry&, const MessageEntry&) = default;
};

/// Chamada de ferramenta (REQ-ACP-18 e 19).
struct ToolCallEntry {
    schema::ToolCallId id;
    std::string title;
    std::optional<std::string> name;
    std::optional<schema::ToolKind> kind;
    /// Status do protocolo. No v1 não existe `cancelled`; veja `cancelled_locally`.
    schema::ToolCallStatus status = schema::ToolCallStatus::pending;
    std::vector<schema::ToolCallContent> content;
    std::vector<schema::ToolCallLocation> locations;
    std::optional<core::RawJson> raw_input;
    std::optional<core::RawJson> raw_output;
    /// Criada por um `tool_call_update` de ID ainda desconhecido.
    bool partial = false;
    /// O cliente cancelou o turno enquanto a chamada não tinha terminado (REQ-ACP-19).
    bool cancelled_locally = false;

    friend bool operator==(const ToolCallEntry&, const ToolCallEntry&) = default;
};

/// Item da linha do tempo, com índice estável para a interface (REQ-ACP-21).
struct TimelineEntry {
    std::size_t index = 0;
    std::variant<MessageEntry, ToolCallEntry> item;

    friend bool operator==(const TimelineEntry&, const TimelineEntry&) = default;
};

/// Estado do turno local da sessão (REQ-ACP-5 a 7).
struct TurnState {
    bool active = false;
    /// Número do turno atual; cresce a cada `prompt()` (padrão P14).
    std::uint64_t generation = 0;
    bool cancel_requested = false;
    /// Motivo de parada do último turno encerrado com resposta.
    std::optional<schema::StopReason> last_stop_reason;

    friend bool operator==(const TurnState&, const TurnState&) = default;
};

/// Estado de uma sessão no cliente, derivado só dos updates e dos eventos locais (seção 7.4).
struct SessionState {
    std::vector<TimelineEntry> timeline;
    /// Posição na `timeline` de cada tool call, pelo ID.
    std::map<std::string, std::size_t> tool_call_index;
    /// Plano mais recente enviado como `plan`.
    std::optional<schema::Plan> plan;
    /// Planos nomeados de `plan_update`, removidos por `plan_removed`.
    std::map<std::string, schema::PlanUpdateContent> plans;
    std::vector<schema::AvailableCommand> available_commands;
    std::optional<schema::SessionModeId> current_mode;
    std::optional<schema::SessionModeState> modes;
    std::vector<schema::SessionConfigOption> config_options;
    std::optional<std::string> title;
    std::optional<std::string> updated_at;
    std::optional<schema::UsageUpdate> usage;
    std::vector<schema::Notice> notices;
    /// Compactações por ID, com o resumo montado de `compaction_summary_chunk`.
    std::map<std::string, schema::CompactionUpdate> compactions;
    /// Último estado conhecido de cada subagente, pelo ID da sessão dele.
    std::map<std::string, schema::SubagentUpdate> subagents;
    TurnState turn;
    /// Updates de tipo desconhecido recebidos (REQ-ACP-20).
    std::size_t unknown_updates = 0;

    friend bool operator==(const SessionState&, const SessionState&) = default;
};

} // namespace acp::client
