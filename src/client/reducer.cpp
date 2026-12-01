#include "acp/client/reducer.hpp"

#include <ranges>
#include <utility>

namespace acp::client {

namespace {

template <class... Fs>
struct overloaded : Fs... {
    using Fs::operator()...;
};

bool same_text_annotations(const schema::TextContent& lhs, const schema::TextContent& rhs) {
    return lhs.annotations == rhs.annotations && lhs.meta == rhs.meta;
}

// REQ-ACP-17: com messageId, anexa à mensagem desse ID; sem ele, à última entrada se for do
// mesmo papel; caso contrário, cria uma entrada.
void append_chunk(SessionState& state, MessageRole role,
                  const std::optional<schema::MessageId>& message_id,
                  const schema::ContentBlock& block) {
    if (message_id.has_value()) {
        for (auto& entry : std::views::reverse(state.timeline)) {
            auto* message = std::get_if<MessageEntry>(&entry.item);
            if (message != nullptr && message->message_id == message_id && message->role == role) {
                append_content(message->content, block);
                return;
            }
        }
    } else if (!state.timeline.empty()) {
        auto* message = std::get_if<MessageEntry>(&state.timeline.back().item);
        if (message != nullptr && message->role == role && !message->message_id.has_value()) {
            append_content(message->content, block);
            return;
        }
    }
    MessageEntry entry{.role = role, .message_id = message_id, .content = {}};
    append_content(entry.content, block);
    state.timeline.push_back(
        TimelineEntry{.index = state.timeline.size(), .item = std::move(entry)});
}

ToolCallEntry& tool_entry(SessionState& state, const schema::ToolCallId& id, bool& created) {
    const auto it = state.tool_call_index.find(id.value());
    if (it != state.tool_call_index.end()) {
        created = false;
        return std::get<ToolCallEntry>(state.timeline[it->second].item);
    }
    created = true;
    const std::size_t index = state.timeline.size();
    state.tool_call_index.emplace(id.value(), index);
    ToolCallEntry entry;
    entry.id = id;
    state.timeline.push_back(TimelineEntry{.index = index, .item = std::move(entry)});
    return std::get<ToolCallEntry>(state.timeline.back().item);
}

// REQ-ACP-18: tool_call cria ou substitui a entrada, mantendo a posição.
void apply_tool_call(SessionState& state, const schema::ToolCall& call) {
    bool created = false;
    auto& entry = tool_entry(state, call.tool_call_id, created);
    const bool cancelled = entry.cancelled_locally;
    entry = ToolCallEntry{};
    entry.id = call.tool_call_id;
    entry.title = call.title;
    entry.name = call.name;
    entry.kind = call.kind;
    entry.status = call.status.value_or(schema::ToolCallStatus::pending);
    entry.content = call.content.value_or(std::vector<schema::ToolCallContent>{});
    entry.locations = call.locations.value_or(std::vector<schema::ToolCallLocation>{});
    entry.raw_input = call.raw_input;
    entry.raw_output = call.raw_output;
    entry.cancelled_locally = cancelled;
}

// REQ-ACP-18: tool_call_update altera só os campos presentes; ID desconhecido cria entrada
// parcial.
void apply_tool_call_update(SessionState& state, const schema::ToolCallUpdate& update) {
    bool created = false;
    auto& entry = tool_entry(state, update.tool_call_id, created);
    if (created) {
        entry.partial = true;
    }
    if (update.title) {
        entry.title = *update.title;
    }
    if (update.name) {
        entry.name = update.name;
    }
    if (update.kind) {
        entry.kind = update.kind;
    }
    if (update.status) {
        entry.status = *update.status;
    }
    if (update.content) {
        entry.content = *update.content;
    }
    if (update.locations) {
        entry.locations = *update.locations;
    }
    if (update.raw_input) {
        entry.raw_input = update.raw_input;
    }
    if (update.raw_output) {
        entry.raw_output = update.raw_output;
    }
}

const schema::PlanId& plan_id_of(const schema::PlanUpdateContent& content) {
    return std::visit([](const auto& plan) -> const schema::PlanId& { return plan.plan_id; },
                      content);
}

bool finished(schema::ToolCallStatus status) {
    return status == schema::ToolCallStatus::completed || status == schema::ToolCallStatus::failed;
}

} // namespace

void append_content(std::vector<schema::ContentBlock>& content, const schema::ContentBlock& block) {
    if (!content.empty()) {
        auto* last = std::get_if<schema::TextContent>(&content.back());
        const auto* next = std::get_if<schema::TextContent>(&block);
        if (last != nullptr && next != nullptr && same_text_annotations(*last, *next)) {
            last->text += next->text;
            return;
        }
    }
    content.push_back(block);
}

SessionState apply(SessionState state, const schema::SessionUpdate& update) {
    // REQ-ACP-20: uma alternativa por variante, sem caso padrão.
    std::visit(
        overloaded{
            [&](const schema::UserMessageChunk& chunk) {
                append_chunk(state, MessageRole::user, chunk.message_id, chunk.content);
            },
            [&](const schema::AgentMessageChunk& chunk) {
                append_chunk(state, MessageRole::agent, chunk.message_id, chunk.content);
            },
            [&](const schema::AgentThoughtChunk& chunk) {
                append_chunk(state, MessageRole::agent_thought, chunk.message_id, chunk.content);
            },
            [&](const schema::ToolCall& call) { apply_tool_call(state, call); },
            [&](const schema::ToolCallUpdate& call) { apply_tool_call_update(state, call); },
            [&](const schema::Plan& plan) { state.plan = plan; },
            [&](const schema::PlanUpdate& plan) {
                state.plans.insert_or_assign(plan_id_of(plan.plan).value(), plan.plan);
            },
            [&](const schema::PlanRemoved& removed) { state.plans.erase(removed.plan_id.value()); },
            [&](const schema::AvailableCommandsUpdate& commands) {
                state.available_commands = commands.available_commands;
            },
            [&](const schema::CurrentModeUpdate& mode) {
                state.current_mode = mode.current_mode_id;
                if (state.modes) {
                    state.modes->current_mode_id = mode.current_mode_id;
                }
            },
            [&](const schema::ConfigOptionUpdate& options) {
                state.config_options = options.config_options;
            },
            [&](const schema::SessionInfoUpdate& info) {
                if (info.title) {
                    state.title = info.title;
                }
                if (info.updated_at) {
                    state.updated_at = info.updated_at;
                }
            },
            [&](const schema::UsageUpdate& usage) { state.usage = usage; },
            [&](const schema::Notice& notice) { state.notices.push_back(notice); },
            [&](const schema::CompactionUpdate& compaction) {
                auto& entry = state.compactions[compaction.compaction_id.value()];
                auto summary = std::move(entry.summary);
                entry = compaction;
                if (!entry.summary) {
                    entry.summary = std::move(summary);
                }
            },
            [&](const schema::CompactionSummaryChunk& chunk) {
                auto& entry = state.compactions[chunk.compaction_id.value()];
                entry.compaction_id = chunk.compaction_id;
                if (!entry.summary) {
                    entry.summary.emplace();
                }
                append_content(*entry.summary, chunk.content);
            },
            [&](const schema::SubagentUpdate& subagent) {
                state.subagents.insert_or_assign(subagent.session_id.value(), subagent);
            },
            [&](const schema::SessionMessage& message) {
                MessageEntry entry{
                    .role = MessageRole::session, .message_id = message.message_id, .content = {}};
                for (const auto& block :
                     message.content.value_or(std::vector<schema::ContentBlock>{})) {
                    append_content(entry.content, block);
                }
                state.timeline.push_back(
                    TimelineEntry{.index = state.timeline.size(), .item = std::move(entry)});
            },
            [&](const schema::SessionMessageChunk& chunk) {
                append_chunk(state, MessageRole::session, chunk.message_id, chunk.content);
            },
            [&](const schema::SessionUpdateUnknown& /*unknown*/) { ++state.unknown_updates; },
        },
        update);
    return state;
}

SessionState apply(SessionState state, const LocalEvent& event) {
    std::visit(overloaded{
                   [&](const TurnStarted& started) {
                       state.turn.active = true;
                       state.turn.generation = started.generation;
                       state.turn.cancel_requested = false;
                   },
                   [&](const CancelRequested& cancel) {
                       if (!state.turn.active || state.turn.generation != cancel.generation) {
                           return;
                       }
                       state.turn.cancel_requested = true;
                       // REQ-ACP-6: tool calls não finalizadas ficam canceladas no estado local.
                       for (auto& entry : state.timeline) {
                           if (auto* call = std::get_if<ToolCallEntry>(&entry.item);
                               call != nullptr && !finished(call->status)) {
                               call->cancelled_locally = true;
                           }
                       }
                   },
                   [&](const TurnEnded& ended) {
                       if (state.turn.generation != ended.generation) {
                           return;
                       }
                       state.turn.active = false;
                       if (ended.stop_reason) {
                           state.turn.last_stop_reason = ended.stop_reason;
                       }
                   },
               },
               event);
    return state;
}

} // namespace acp::client
