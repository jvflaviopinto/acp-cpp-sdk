// T4.1 a T4.5: negociação, capabilities por registro, gates, roteamento, turnos, permissões e
// cancelamento do v1 contra um agente cru (AT-13 e REQ-ACP-1 a 10).

#include "acp/acp.hpp"

#include "support/manual_executor.hpp"
#include "support/raw_end.hpp"
#include <catch2/catch_test_macros.hpp>
#include <nlohmann/json.hpp>

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace schema = acp::schema;
using acp::core::ErrorKind;
using acp::core::Result;
using acp::transport::MemorySide;
using acp::transport::MemoryTransport;
using nlohmann::json;

namespace {

struct ClientFixture {
    explicit ClientFixture(acp::client::Handlers handlers = {}) {
        auto pair = MemoryTransport::make_pair();
        link = pair.link;
        agent = std::make_unique<acp::test::RawEnd>(std::move(pair.second));
        acp::client::Options options;
        options.executor = executor.executor();
        connector.emplace(std::move(pair.first), std::move(handlers), std::move(options));
    }

    void run() { acp::test::drive(*link, executor); }

    /// Último pedido recebido pelo agente.
    json last() {
        auto all = agent->take();
        REQUIRE_FALSE(all.empty());
        return all.back();
    }

    /// Faz o handshake com `caps` como capabilities do agente.
    void connect(json caps = json::object(), int version = 1) {
        connector->initialize(schema::Implementation{.name = "test", .version = "1"},
                              [this](Result<acp::client::Connection> result) {
                                  init_result =
                                      result.has_value() ? ErrorKind::closed : result.error().kind;
                                  if (result) {
                                      connection.emplace(std::move(*result));
                                  }
                              });
        run();
        const auto request = last();
        CHECK(request["method"] == "initialize");
        agent->send(json{{"jsonrpc", "2.0"},
                         {"id", request["id"]},
                         {"result",
                          {{"protocolVersion", version},
                           {"agentCapabilities", caps},
                           {"agentInfo", {{"name", "raw"}, {"version", "0"}}}}}}
                        .dump());
        run();
    }

    acp::client::Session open_session() {
        std::optional<acp::client::Session> session;
        schema::NewSessionRequest request{};
        request.cwd = "/w";
        connection->new_session(request, [&](Result<acp::client::Session> result) {
            REQUIRE(result.has_value());
            session.emplace(std::move(*result));
        });
        run();
        const auto sent = last();
        agent->send(
            json{{"jsonrpc", "2.0"}, {"id", sent["id"]}, {"result", {{"sessionId", "s1"}}}}.dump());
        run();
        REQUIRE(session.has_value());
        return std::move(*session);
    }

    acp::test::ManualExecutor executor;
    std::shared_ptr<acp::transport::MemoryLink> link;
    std::unique_ptr<acp::test::RawEnd> agent;
    std::optional<acp::client::Connector> connector;
    std::optional<acp::client::Connection> connection;
    std::optional<ErrorKind> init_result;
};

std::string update_line(const std::string& session, const json& update) {
    return json{{"jsonrpc", "2.0"},
                {"method", "session/update"},
                {"params", {{"sessionId", session}, {"update", update}}}}
        .dump();
}

json agent_chunk(const std::string& text) {
    return json{{"sessionUpdate", "agent_message_chunk"},
                {"content", {{"type", "text"}, {"text", text}}}};
}

} // namespace

TEST_CASE("client capabilities derive from registered handlers", "[client][connector]") {
    acp::client::Handlers handlers;
    handlers.read_text_file = [](schema::ReadTextFileRequest,
                                 acp::rpc::Responder<schema::ReadTextFileResponse>) {};
    handlers.terminal_create = [](schema::CreateTerminalRequest,
                                  acp::rpc::Responder<schema::CreateTerminalResponse>) {};
    ClientFixture f{std::move(handlers)};
    const auto& caps = f.connector->capabilities();
    CHECK(caps.fs->read_text_file == true);
    CHECK(caps.fs->write_text_file == false);
    CHECK(caps.terminal == false); // só com os cinco handlers de terminal
    CHECK_FALSE(caps.elicitation.has_value());

    f.connector->initialize(schema::Implementation{.name = "c", .version = "1"},
                            [](Result<acp::client::Connection>) {});
    f.run();
    const auto request = f.last();
    CHECK(request["params"]["protocolVersion"] == 1);
    CHECK(request["params"]["clientCapabilities"]["fs"]["readTextFile"] == true);
    CHECK(request["params"]["clientCapabilities"]["fs"]["writeTextFile"] == false);
    CHECK(request["params"]["clientInfo"]["name"] == "c");
}

TEST_CASE("initialize stores agent capabilities and info", "[client][connector]") {
    ClientFixture f;
    f.connect(json{{"loadSession", true}});
    REQUIRE(f.connection.has_value());
    CHECK(f.connection->protocol_version() == 1);
    CHECK(f.connection->agent_capabilities().load_session == true);
    CHECK(f.connection->agent_info()->name == "raw");
    CHECK(f.connection->is_open());
}

TEST_CASE("unsupported protocol version closes the connection", "[client][connector]") {
    ClientFixture f;
    f.connect(json::object(), 2);
    CHECK_FALSE(f.connection.has_value());
    CHECK(f.init_result == ErrorKind::unsupported);
    CHECK(f.agent->eof());
}

TEST_CASE("missing capabilities fail with unsupported and zero bytes", "[client][gates]") {
    ClientFixture f;
    f.connect();
    auto session = f.open_session();
    const auto before = f.link->bytes_written(MemorySide::first);

    std::vector<ErrorKind> errors;
    auto record = [&](auto result) { errors.push_back(result.error().kind); };
    schema::LoadSessionRequest load{};
    load.session_id = schema::SessionId{"old"};
    f.connection->load_session(load, record);
    f.connection->list_sessions({}, record);
    f.connection->close_session(schema::SessionId{"s1"}, record);
    f.connection->delete_session(schema::SessionId{"s1"}, record);
    f.connection->logout(record);
    schema::ResumeSessionRequest resume{};
    f.connection->resume_session(resume, record);
    session.prompt({acp::image("AAAA", "image/png")}, record);
    session.prompt({acp::audio("AAAA", "audio/wav")}, record);
    session.prompt({acp::embedded_text("file:///a", "x")}, record);
    schema::NewSessionRequest with_http{};
    with_http.mcp_servers.emplace_back(schema::McpServerHttp{.name = "m", .url = "http://x"});
    f.connection->new_session(with_http, record);
    CHECK(errors.empty()); // concluem pelo executor
    f.run();
    CHECK(errors == std::vector<ErrorKind>(10, ErrorKind::unsupported));
    CHECK(f.link->bytes_written(MemorySide::first) == before);
}

TEST_CASE("updates are routed by sessionId; unknown sessions go to unrouted_update",
          "[client][session]") {
    std::vector<std::string> unrouted;
    acp::client::Handlers handlers;
    handlers.unrouted_update = [&](schema::SessionNotification note) {
        unrouted.push_back(note.session_id.value());
    };
    ClientFixture f{std::move(handlers)};
    f.connect();
    auto session = f.open_session();
    int updates = 0;
    session.on_update([&](const schema::SessionUpdate&, const acp::client::SessionState& state) {
        ++updates;
        CHECK(state.timeline.size() == 1);
    });
    f.agent->send(update_line("s1", agent_chunk("hello")));
    f.agent->send(update_line("subagent-7", agent_chunk("from a subagent")));
    f.run();
    CHECK(updates == 1);
    CHECK(unrouted == std::vector<std::string>{"subagent-7"});
    CHECK(f.connection->is_open());
}

TEST_CASE("one active turn per session; old handle does not affect a new turn",
          "[client][session]") {
    ClientFixture f;
    f.connect();
    auto session = f.open_session();
    std::vector<std::string> outcomes;
    auto first = session.prompt({acp::text("1")}, [&](Result<schema::PromptResponse> r) {
        outcomes.push_back(r ? "end" : std::string{acp::core::to_string(r.error().kind)});
    });
    session.prompt({acp::text("2")}, [&](Result<schema::PromptResponse> r) {
        outcomes.push_back(r ? "end" : std::string{acp::core::to_string(r.error().kind)});
    });
    f.run();
    CHECK(outcomes == std::vector<std::string>{"invalid_state"});
    const auto prompt = f.last();
    CHECK(prompt["method"] == "session/prompt");
    CHECK(first.active());
    f.agent->send(
        json{{"jsonrpc", "2.0"}, {"id", prompt["id"]}, {"result", {{"stopReason", "end_turn"}}}}
            .dump());
    f.run();
    CHECK_FALSE(first.active());

    auto second = session.prompt({acp::text("3")}, [](Result<schema::PromptResponse>) {});
    f.run();
    (void)f.agent->take();
    first.cancel(); // handle antigo: nenhum efeito
    f.run();
    CHECK(f.agent->take().empty());
    CHECK(second.active());
    CHECK_FALSE(session.state().turn.cancel_requested);
}

TEST_CASE("cancel sends session/cancel, cancels pending permissions and keeps the turn",
          "[client][cancel]") {
    std::optional<acp::client::PermissionResponder> pending;
    int dialog_closed = 0;
    acp::client::Handlers handlers;
    handlers.request_permission = [&](schema::RequestPermissionRequest,
                                      acp::client::PermissionResponder responder) {
        responder.on_cancel([&] { ++dialog_closed; });
        pending.emplace(std::move(responder));
    };
    ClientFixture f{std::move(handlers)};
    f.connect();
    auto session = f.open_session();
    std::optional<Result<schema::PromptResponse>> outcome;
    auto turn = session.prompt({acp::text("go")},
                               [&](Result<schema::PromptResponse> r) { outcome = std::move(r); });
    f.run();
    const auto prompt = f.last();

    f.agent->send(update_line("s1", json{{"sessionUpdate", "tool_call"},
                                         {"toolCallId", "t1"},
                                         {"title", "run"},
                                         {"status", "in_progress"}}));
    f.agent->send(
        json{{"jsonrpc", "2.0"},
             {"id", "perm-1"},
             {"method", "session/request_permission"},
             {"params",
              {{"sessionId", "s1"},
               {"toolCall", {{"toolCallId", "t1"}}},
               {"options",
                json::array({{{"optionId", "ok"}, {"name", "Ok"}, {"kind", "allow_once"}}})}}}}
            .dump());
    f.run();
    REQUIRE(pending.has_value());

    turn.cancel();
    turn.cancel();             // idempotente
    CHECK(dialog_closed == 0); // on_cancel nunca dentro da chamada
    f.run();
    auto sent = f.agent->take();
    REQUIRE(sent.size() == 2);
    CHECK(sent[0]["method"] == "session/cancel");
    CHECK(sent[1]["id"] == "perm-1");
    CHECK(sent[1]["result"]["outcome"]["outcome"] == "cancelled");
    CHECK(dialog_closed == 1);
    CHECK_FALSE(outcome.has_value()); // o desfecho é a resposta do agente
    CHECK(session.state().turn.cancel_requested);
    const auto& call = std::get<acp::client::ToolCallEntry>(session.state().timeline.at(0).item);
    CHECK(call.cancelled_locally);

    // Updates depois do cancelamento continuam sendo aplicados (REQ-ACP-8).
    f.agent->send(update_line("s1", agent_chunk("late")));
    f.agent->send(
        json{{"jsonrpc", "2.0"}, {"id", prompt["id"]}, {"result", {{"stopReason", "cancelled"}}}}
            .dump());
    f.run();
    REQUIRE(outcome.has_value());
    CHECK((*outcome)->stop_reason == schema::StopReason::cancelled);
    CHECK(session.state().timeline.size() == 2);
    pending->select(schema::PermissionOptionId{"ok"}); // já respondido: sem efeito
    f.run();
    CHECK(f.agent->take().empty());
}

TEST_CASE("abandoned permission responder answers cancelled", "[client][permission]") {
    acp::client::Handlers handlers;
    handlers.request_permission = [](schema::RequestPermissionRequest,
                                     acp::client::PermissionResponder) {};
    ClientFixture f{std::move(handlers)};
    f.connect();
    f.agent->send(json{
        {"jsonrpc", "2.0"},
        {"id", 9},
        {"method", "session/request_permission"},
        {"params",
         {{"sessionId", "nope"}, {"toolCall", {{"toolCallId", "t"}}}, {"options", json::array()}}}}
                      .dump());
    f.run();
    const auto reply = f.last();
    CHECK(reply["id"] == 9);
    CHECK(reply["result"]["outcome"]["outcome"] == "cancelled");
}

TEST_CASE("$/cancel_request for a pending permission fires on_cancel", "[client][permission]") {
    std::optional<acp::client::PermissionResponder> pending;
    int closed = 0;
    acp::client::Handlers handlers;
    handlers.request_permission = [&](schema::RequestPermissionRequest,
                                      acp::client::PermissionResponder responder) {
        responder.on_cancel([&] { ++closed; });
        pending.emplace(std::move(responder));
    };
    ClientFixture f{std::move(handlers)};
    f.connect();
    f.agent->send(json{
        {"jsonrpc", "2.0"},
        {"id", 5},
        {"method", "session/request_permission"},
        {"params",
         {{"sessionId", "s"}, {"toolCall", {{"toolCallId", "t"}}}, {"options", json::array()}}}}
                      .dump());
    f.run();
    f.agent->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":5}})");
    f.run();
    CHECK(closed == 1);
    pending->cancel();
    f.run();
    CHECK(f.last()["result"]["outcome"]["outcome"] == "cancelled");
}

TEST_CASE("file handlers receive typed requests", "[client][handlers]") {
    acp::client::Handlers handlers;
    handlers.read_text_file = [](schema::ReadTextFileRequest request,
                                 acp::rpc::Responder<schema::ReadTextFileResponse> responder) {
        responder.resolve(schema::ReadTextFileResponse{.content = "contents of " + request.path});
    };
    ClientFixture f{std::move(handlers)};
    f.connect();
    f.agent->send(R"({"jsonrpc":"2.0","id":1,"method":"fs/read_text_file",)"
                  R"("params":{"sessionId":"s","path":"/a.txt"}})");
    f.agent->send(R"({"jsonrpc":"2.0","id":2,"method":"fs/write_text_file",)"
                  R"("params":{"sessionId":"s","path":"/a.txt","content":"x"}})");
    f.run();
    auto replies = f.agent->take();
    REQUIRE(replies.size() == 2);
    CHECK(replies[0]["result"]["content"] == "contents of /a.txt");
    CHECK(replies[1]["error"]["code"] == -32601); // sem handler: capability não anunciada
}

TEST_CASE("cancel does not signal a permission that was already answered", "[client][cancel]") {
    std::optional<acp::client::PermissionResponder> pending;
    int dialog_closed = 0;
    acp::client::Handlers handlers;
    handlers.request_permission = [&](schema::RequestPermissionRequest,
                                      acp::client::PermissionResponder responder) {
        responder.on_cancel([&] { ++dialog_closed; });
        pending.emplace(std::move(responder));
    };
    ClientFixture f{std::move(handlers)};
    f.connect();
    auto session = f.open_session();
    auto turn = session.prompt({acp::text("go")}, [](Result<schema::PromptResponse>) {});
    f.run();
    (void)f.agent->take();
    f.agent->send(
        json{{"jsonrpc", "2.0"},
             {"id", "perm-1"},
             {"method", "session/request_permission"},
             {"params",
              {{"sessionId", "s1"},
               {"toolCall", {{"toolCallId", "t1"}}},
               {"options",
                json::array({{{"optionId", "ok"}, {"name", "Ok"}, {"kind", "allow_once"}}})}}}}
            .dump());
    f.run();
    REQUIRE(pending.has_value());
    pending->select(schema::PermissionOptionId{"ok"}); // respondido; o objeto continua vivo
    f.run();
    turn.cancel();
    f.run();
    auto sent = f.agent->take();
    REQUIRE(sent.size() == 2);
    CHECK(sent[0]["result"]["outcome"]["outcome"] == "selected");
    CHECK(sent[1]["method"] == "session/cancel");
    CHECK(dialog_closed == 0);
}

TEST_CASE("on_update may replace itself from inside the callback", "[client][update]") {
    ClientFixture f;
    f.connect();
    auto session = f.open_session();
    std::vector<std::string> seen;
    // Captura grande o bastante para viver no heap: destruí-la durante a chamada é visível ao ASan.
    auto tag = std::make_shared<std::string>("first-handler-with-a-long-enough-name");
    session.on_update([&session, &seen, tag](const schema::SessionUpdate&,
                                             const acp::client::SessionState&) {
        session.on_update([&seen](const schema::SessionUpdate&, const acp::client::SessionState&) {
            seen.emplace_back("second");
        });
        seen.push_back(*tag); // a captura ainda precisa estar viva aqui
    });
    tag.reset();
    f.agent->send(update_line("s1", agent_chunk("a")));
    f.agent->send(update_line("s1", agent_chunk("b")));
    f.run();
    REQUIRE(seen.size() == 2);
    CHECK(seen[0] == "first-handler-with-a-long-enough-name");
    CHECK(seen[1] == "second");
}
