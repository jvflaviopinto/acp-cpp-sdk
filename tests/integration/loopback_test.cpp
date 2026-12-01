// AT-11 e AT-12: cliente e agente de eco em loopback, em memória.

#include "acp/acp.hpp"

#include "../../examples/echo_agent/echo_agent.hpp"
#include "support/manual_executor.hpp"
#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace schema = acp::schema;
using acp::core::Result;

namespace {

struct Loopback {
    explicit Loopback(acp::client::Handlers handlers = {}) {
        auto pair = acp::transport::MemoryTransport::make_pair();
        link = pair.link;
        agent.emplace(acp::examples::make_echo_agent(std::move(pair.second), executor.executor()));
        agent->start();
        acp::client::Options options;
        options.executor = executor.executor();
        connector.emplace(std::move(pair.first), std::move(handlers), std::move(options));
    }

    void run() { acp::test::drive(*link, executor); }

    void open() {
        connector->initialize(schema::Implementation{.name = "loopback", .version = "1"},
                              [this](Result<acp::client::Connection> result) {
                                  REQUIRE(result.has_value());
                                  connection.emplace(std::move(*result));
                              });
        run();
        REQUIRE(connection.has_value());
        schema::NewSessionRequest request{};
        request.cwd = "/work";
        connection->new_session(request, [this](Result<acp::client::Session> result) {
            REQUIRE(result.has_value());
            session.emplace(std::move(*result));
        });
        run();
        REQUIRE(session.has_value());
    }

    std::string agent_text() const {
        std::string out;
        for (const auto& entry : session->state().timeline) {
            if (const auto* message = std::get_if<acp::client::MessageEntry>(&entry.item);
                message != nullptr && message->role == acp::client::MessageRole::agent) {
                for (const auto& block : message->content) {
                    if (const auto* text = std::get_if<schema::TextContent>(&block)) {
                        out += text->text;
                    }
                }
            }
        }
        return out;
    }

    acp::test::ManualExecutor executor;
    std::shared_ptr<acp::transport::MemoryLink> link;
    std::optional<acp::agent::Connector> agent;
    std::optional<acp::client::Connector> connector;
    std::optional<acp::client::Connection> connection;
    std::optional<acp::client::Session> session;
};

} // namespace

TEST_CASE("loopback: initialize, session, prompt, updates and end_turn",
          "[integration][loopback]") {
    Loopback lb;
    lb.open();
    CHECK(lb.connection->agent_info()->name == "acp-cpp-echo-agent");
    CHECK(lb.session->id().value() == "session-1");

    std::optional<Result<schema::PromptResponse>> outcome;
    int updates = 0;
    lb.session->on_update(
        [&](const schema::SessionUpdate&, const acp::client::SessionState&) { ++updates; });
    lb.session->prompt({acp::text("hello agent")},
                       [&](Result<schema::PromptResponse> r) { outcome = std::move(r); });
    lb.run();
    REQUIRE(outcome.has_value());
    REQUIRE(outcome->has_value());
    CHECK((*outcome)->stop_reason == schema::StopReason::end_turn);
    CHECK(updates == 1);
    CHECK(lb.agent_text() == "hello agent");
    CHECK_FALSE(lb.session->state().turn.active);
}

TEST_CASE("loopback: tool calls reach the client state", "[integration][loopback]") {
    Loopback lb;
    lb.open();
    lb.session->prompt({acp::text("/tool run")}, [](Result<schema::PromptResponse>) {});
    lb.run();
    const auto& state = lb.session->state();
    REQUIRE(state.tool_call_index.size() == 1);
    const auto& call = std::get<acp::client::ToolCallEntry>(state.timeline.at(0).item);
    CHECK(call.status == schema::ToolCallStatus::completed);
    CHECK(call.title == "Echo tool");
}

TEST_CASE("loopback: permission request and selection", "[integration][loopback]") {
    acp::client::Handlers handlers;
    handlers.request_permission = [](schema::RequestPermissionRequest request,
                                     acp::client::PermissionResponder responder) {
        REQUIRE(request.options.size() == 2);
        responder.select(request.options[0].option_id);
    };
    Loopback lb{std::move(handlers)};
    lb.open();
    std::optional<schema::StopReason> stop;
    lb.session->prompt({acp::text("/permission")},
                       [&](Result<schema::PromptResponse> r) { stop = r->stop_reason; });
    lb.run();
    CHECK(stop == schema::StopReason::end_turn);
    CHECK(lb.agent_text() == "selected allow");
}

TEST_CASE("loopback: cancel ends the turn with stopReason cancelled", "[integration][cancel]") {
    Loopback lb;
    lb.open();
    std::optional<schema::StopReason> stop;
    auto turn = lb.session->prompt(
        {acp::text("/wait")}, [&](Result<schema::PromptResponse> r) { stop = r->stop_reason; });
    lb.run();
    CHECK_FALSE(stop.has_value());
    CHECK(turn.active());
    turn.cancel();
    lb.run();
    CHECK(stop == schema::StopReason::cancelled);
    CHECK_FALSE(turn.active());

    // Handle antigo não afeta o turno novo (REQ-ACP-7).
    std::optional<schema::StopReason> second;
    auto next = lb.session->prompt(
        {acp::text("again")}, [&](Result<schema::PromptResponse> r) { second = r->stop_reason; });
    turn.cancel();
    lb.run();
    CHECK(second == schema::StopReason::end_turn);
}

TEST_CASE("loopback: cancel concludes the pending permission with cancelled",
          "[integration][cancel]") {
    std::optional<acp::client::PermissionResponder> pending;
    acp::client::Handlers handlers;
    handlers.request_permission = [&](schema::RequestPermissionRequest,
                                      acp::client::PermissionResponder responder) {
        pending.emplace(std::move(responder));
    };
    Loopback lb{std::move(handlers)};
    lb.open();
    std::optional<schema::StopReason> stop;
    auto turn =
        lb.session->prompt({acp::text("/permission")},
                           [&](Result<schema::PromptResponse> r) { stop = r->stop_reason; });
    lb.run();
    REQUIRE(pending.has_value());
    turn.cancel();
    lb.run();
    CHECK(pending->completed());
    // O agente recebeu `cancelled` e encerrou o turno; o update tardio foi aplicado.
    CHECK(stop == schema::StopReason::cancelled);
    CHECK(lb.agent_text() == "cancelled");
}
