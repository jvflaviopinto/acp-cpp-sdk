// AT-14: reducer puro. Um caso por variante, chunks com e sem messageId, update parcial de tool
// call e variante desconhecida (REQ-ACP-16 a 21).

#include "acp/client/reducer.hpp"

#include "acp/content.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <variant>

namespace schema = acp::schema;
using acp::client::CancelRequested;
using acp::client::LocalEvent;
using acp::client::MessageEntry;
using acp::client::MessageRole;
using acp::client::SessionState;
using acp::client::ToolCallEntry;
using acp::client::TurnEnded;
using acp::client::TurnStarted;

namespace {

schema::SessionUpdate agent_chunk(std::string text, std::optional<std::string> id = {}) {
    schema::AgentMessageChunk chunk{};
    chunk.content = acp::text(std::move(text));
    if (id) {
        chunk.message_id = schema::MessageId{*id};
    }
    return chunk;
}

const MessageEntry& message(const SessionState& state, std::size_t index) {
    return std::get<MessageEntry>(state.timeline.at(index).item);
}

std::string text_of(const MessageEntry& entry) {
    return std::get<schema::TextContent>(entry.content.at(0)).text;
}

const ToolCallEntry& tool(const SessionState& state, const std::string& id) {
    return std::get<ToolCallEntry>(state.timeline.at(state.tool_call_index.at(id)).item);
}

} // namespace

TEST_CASE("reducer is pure", "[client][reducer]") {
    const SessionState start;
    const auto update = agent_chunk("hi");
    CHECK(acp::client::apply(start, update) == acp::client::apply(start, update));
    CHECK(start.timeline.empty());
}

TEST_CASE("chunks without messageId join the last entry of the same role", "[client][reducer]") {
    SessionState state;
    state = acp::client::apply(state, agent_chunk("Hel"));
    state = acp::client::apply(state, agent_chunk("lo"));
    REQUIRE(state.timeline.size() == 1);
    CHECK(text_of(message(state, 0)) == "Hello");

    schema::UserMessageChunk user{};
    user.content = acp::text("q");
    state = acp::client::apply(state, schema::SessionUpdate{user});
    state = acp::client::apply(state, agent_chunk("again"));
    REQUIRE(state.timeline.size() == 3);
    CHECK(message(state, 1).role == MessageRole::user);
    CHECK(message(state, 2).role == MessageRole::agent);
    CHECK(state.timeline[2].index == 2);
}

TEST_CASE("chunks with messageId join the message with that id", "[client][reducer]") {
    SessionState state;
    state = acp::client::apply(state, agent_chunk("a", "m1"));
    state = acp::client::apply(state, agent_chunk("x", "m2"));
    state = acp::client::apply(state, agent_chunk("b", "m1"));
    REQUIRE(state.timeline.size() == 2);
    CHECK(text_of(message(state, 0)) == "ab");
    CHECK(text_of(message(state, 1)) == "x");
}

TEST_CASE("thought chunks are a separate role", "[client][reducer]") {
    SessionState state;
    schema::AgentThoughtChunk thought{};
    thought.content = acp::text("thinking");
    state = acp::client::apply(state, schema::SessionUpdate{thought});
    state = acp::client::apply(state, agent_chunk("answer"));
    REQUIRE(state.timeline.size() == 2);
    CHECK(message(state, 0).role == MessageRole::agent_thought);
}

TEST_CASE("tool_call creates or replaces and tool_call_update patches", "[client][reducer]") {
    SessionState state;
    schema::ToolCall call{};
    call.tool_call_id = schema::ToolCallId{"t1"};
    call.title = "Read file";
    call.kind = schema::ToolKind::read;
    state = acp::client::apply(state, schema::SessionUpdate{call});
    CHECK(tool(state, "t1").status == schema::ToolCallStatus::pending);

    schema::ToolCallUpdate update{};
    update.tool_call_id = schema::ToolCallId{"t1"};
    update.status = schema::ToolCallStatus::completed;
    state = acp::client::apply(state, schema::SessionUpdate{update});
    CHECK(tool(state, "t1").title == "Read file");
    CHECK(tool(state, "t1").status == schema::ToolCallStatus::completed);
    CHECK(tool(state, "t1").kind == schema::ToolKind::read);

    call.title = "Read other file";
    state = acp::client::apply(state, schema::SessionUpdate{call});
    REQUIRE(state.timeline.size() == 1);
    CHECK(tool(state, "t1").title == "Read other file");
}

TEST_CASE("update for an unknown tool call creates a partial entry", "[client][reducer]") {
    SessionState state;
    schema::ToolCallUpdate update{};
    update.tool_call_id = schema::ToolCallId{"late"};
    update.title = "found";
    state = acp::client::apply(state, schema::SessionUpdate{update});
    CHECK(tool(state, "late").partial);
    CHECK(tool(state, "late").title == "found");
}

TEST_CASE("cancel marks unfinished tool calls locally", "[client][reducer]") {
    SessionState state;
    state = acp::client::apply(state, LocalEvent{TurnStarted{1}});
    for (const char* id : {"a", "b"}) {
        schema::ToolCall call{};
        call.tool_call_id = schema::ToolCallId{id};
        state = acp::client::apply(state, schema::SessionUpdate{call});
    }
    schema::ToolCallUpdate done{};
    done.tool_call_id = schema::ToolCallId{"b"};
    done.status = schema::ToolCallStatus::completed;
    state = acp::client::apply(state, schema::SessionUpdate{done});

    state = acp::client::apply(state, LocalEvent{CancelRequested{1}});
    CHECK(state.turn.cancel_requested);
    CHECK(tool(state, "a").cancelled_locally);
    CHECK(tool(state, "a").status
          == schema::ToolCallStatus::pending); // status do protocolo intacto
    CHECK_FALSE(tool(state, "b").cancelled_locally);

    state = acp::client::apply(state, LocalEvent{TurnEnded{1, schema::StopReason::cancelled}});
    CHECK_FALSE(state.turn.active);
    CHECK(state.turn.last_stop_reason == schema::StopReason::cancelled);
}

TEST_CASE("events of an old generation do not affect a new turn", "[client][reducer]") {
    SessionState state;
    state = acp::client::apply(state, LocalEvent{TurnStarted{1}});
    state = acp::client::apply(state, LocalEvent{TurnEnded{1, schema::StopReason::end_turn}});
    state = acp::client::apply(state, LocalEvent{TurnStarted{2}});
    state = acp::client::apply(state, LocalEvent{CancelRequested{1}});
    state = acp::client::apply(state, LocalEvent{TurnEnded{1, std::nullopt}});
    CHECK(state.turn.active);
    CHECK_FALSE(state.turn.cancel_requested);
}

TEST_CASE("every other variant updates its part of the state", "[client][reducer]") {
    SessionState state;

    schema::Plan plan{};
    plan.entries.push_back(schema::PlanEntry{.content = "step",
                                             .priority = schema::PlanEntryPriority::high,
                                             .status = schema::PlanEntryStatus::pending,
                                             .meta = std::nullopt});
    state = acp::client::apply(state, schema::SessionUpdate{plan});
    REQUIRE(state.plan.has_value());
    CHECK(state.plan->entries.size() == 1);

    schema::PlanUpdate named{};
    named.plan = schema::PlanMarkdown{.plan_id = schema::PlanId{"p1"},
                                      .content = "# plan",
                                      .path = std::nullopt,
                                      .meta = std::nullopt};
    state = acp::client::apply(state, schema::SessionUpdate{named});
    CHECK(state.plans.contains("p1"));
    state = acp::client::apply(
        state, schema::SessionUpdate{schema::PlanRemoved{schema::PlanId{"p1"}, {}}});
    CHECK_FALSE(state.plans.contains("p1"));

    schema::AvailableCommandsUpdate commands{};
    commands.available_commands.push_back(schema::AvailableCommand{
        .name = "web", .description = "search", .input = std::nullopt, .meta = std::nullopt});
    state = acp::client::apply(state, schema::SessionUpdate{commands});
    CHECK(state.available_commands.size() == 1);

    state = acp::client::apply(
        state, schema::SessionUpdate{schema::CurrentModeUpdate{schema::SessionModeId{"code"}, {}}});
    CHECK(state.current_mode == schema::SessionModeId{"code"});

    schema::ConfigOptionUpdate options{};
    options.config_options.emplace_back();
    state = acp::client::apply(state, schema::SessionUpdate{options});
    CHECK(state.config_options.size() == 1);

    schema::SessionInfoUpdate info{};
    info.title = "Title";
    state = acp::client::apply(state, schema::SessionUpdate{info});
    CHECK(state.title == "Title");

    schema::UsageUpdate usage{};
    usage.used = 10;
    usage.size = 100;
    state = acp::client::apply(state, schema::SessionUpdate{usage});
    CHECK(state.usage->used == 10U);

    schema::Notice notice{};
    notice.title = "heads up";
    state = acp::client::apply(state, schema::SessionUpdate{notice});
    CHECK(state.notices.size() == 1);

    schema::CompactionUpdate compaction{};
    compaction.compaction_id = schema::CompactionId{"c1"};
    state = acp::client::apply(state, schema::SessionUpdate{compaction});
    schema::CompactionSummaryChunk summary{};
    summary.compaction_id = schema::CompactionId{"c1"};
    summary.content = acp::text("sum");
    state = acp::client::apply(state, schema::SessionUpdate{summary});
    CHECK(state.compactions.at("c1").summary->size() == 1);

    schema::SubagentUpdate subagent{};
    subagent.session_id = schema::SessionId{"sub"};
    state = acp::client::apply(state, schema::SessionUpdate{subagent});
    CHECK(state.subagents.contains("sub"));

    schema::SessionMessage msg{};
    msg.message_id = schema::MessageId{"sm"};
    msg.content = std::vector<schema::ContentBlock>{acp::text("x")};
    state = acp::client::apply(state, schema::SessionUpdate{msg});
    schema::SessionMessageChunk msg_chunk{};
    msg_chunk.message_id = schema::MessageId{"sm"};
    msg_chunk.content = acp::text("y");
    state = acp::client::apply(state, schema::SessionUpdate{msg_chunk});
    const auto& session_message = message(state, state.timeline.size() - 1);
    CHECK(session_message.role == MessageRole::session);
    CHECK(text_of(session_message) == "xy");
}

TEST_CASE("unknown variant leaves the state unchanged and counts", "[client][reducer]") {
    SessionState state;
    state = acp::client::apply(state, agent_chunk("a"));
    const auto before = state;
    schema::SessionUpdateUnknown unknown{};
    unknown.tag = "x_future";
    state = acp::client::apply(state, schema::SessionUpdate{unknown});
    CHECK(state.unknown_updates == 1);
    state.unknown_updates = 0;
    CHECK(state == before);
}
