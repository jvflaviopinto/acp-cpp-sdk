// T5.1 e T5.2: guarda antes de initialize, capabilities por registro, sessões desconhecidas e
// cancelamento no PromptContext (REQ-ACP-12 a 15).

#include "acp/acp.hpp"

#include "support/manual_executor.hpp"
#include "support/raw_end.hpp"
#include <catch2/catch_test_macros.hpp>
#include <nlohmann/json.hpp>

#include <memory>
#include <optional>
#include <string>
#include <utility>

namespace schema = acp::schema;
using acp::agent::PromptContext;
using acp::agent::Reply;
using acp::transport::MemorySide;
using acp::transport::MemoryTransport;
using nlohmann::json;

namespace {

struct AgentFixture {
    explicit AgentFixture(acp::agent::Handlers handlers) {
        if (!handlers.new_session) {
            handlers.new_session = [](schema::NewSessionRequest,
                                      Reply<schema::NewSessionResponse> reply) {
                reply.resolve(schema::NewSessionResponse{.session_id = schema::SessionId{"s1"}});
            };
        }
        auto pair = MemoryTransport::make_pair();
        link = pair.link;
        client = std::make_unique<acp::test::RawEnd>(std::move(pair.second));
        acp::agent::Options options;
        options.executor = executor.executor();
        options.agent_info = schema::Implementation{.name = "agent", .version = "1"};
        options.extra_capabilities.prompt_capabilities = schema::PromptCapabilities{.image = true};
        connector.emplace(std::move(pair.first), std::move(handlers), std::move(options));
        connector->start();
    }

    void run() { acp::test::drive(*link, executor); }

    json request(const json& id, const std::string& method, const json& params) {
        client->send(
            json{{"jsonrpc", "2.0"}, {"id", id}, {"method", method}, {"params", params}}.dump());
        run();
        auto all = client->take();
        REQUIRE_FALSE(all.empty());
        return all.back();
    }

    json initialize(const json& caps = json::object()) {
        return request(0, "initialize", {{"protocolVersion", 1}, {"clientCapabilities", caps}});
    }

    acp::test::ManualExecutor executor;
    std::shared_ptr<acp::transport::MemoryLink> link;
    std::unique_ptr<acp::test::RawEnd> client;
    std::optional<acp::agent::Connector> connector;
};

} // namespace

TEST_CASE("requests before initialize receive -32600 without reaching handlers",
          "[agent][initialize]") {
    bool reached = false;
    acp::agent::Handlers handlers;
    handlers.new_session = [&](schema::NewSessionRequest, Reply<schema::NewSessionResponse>) {
        reached = true;
    };
    AgentFixture f{std::move(handlers)};
    CHECK(
        f.request(1, "session/new", {{"cwd", "/"}, {"mcpServers", json::array()}})["error"]["code"]
        == -32600);
    CHECK(f.request(2, "_vendor/x", json::object())["error"]["code"] == -32600);
    CHECK_FALSE(reached);

    const auto init = f.initialize();
    CHECK(init["result"]["protocolVersion"] == 1);
    CHECK(f.request(3, "_vendor/x", json::object())["error"]["code"] == -32601);
    CHECK(f.request(4, "initialize", {{"protocolVersion", 1}})["error"]["code"] == -32600);
}

TEST_CASE("agent capabilities derive from registered handlers", "[agent][capabilities]") {
    acp::agent::Handlers handlers;
    handlers.load_session = [](schema::LoadSessionRequest, Reply<schema::LoadSessionResponse>) {};
    handlers.list_sessions = [](schema::ListSessionsRequest, Reply<schema::ListSessionsResponse>) {
    };
    AgentFixture f{std::move(handlers)};
    const auto init = f.initialize();
    const auto& caps = init["result"]["agentCapabilities"];
    CHECK(caps["loadSession"] == true);
    CHECK(caps["sessionCapabilities"].contains("list"));
    CHECK_FALSE(caps["sessionCapabilities"].contains("resume"));
    CHECK_FALSE(caps["sessionCapabilities"].contains("close"));
    CHECK_FALSE(caps["auth"].contains("logout"));
    CHECK(caps["promptCapabilities"]["image"] == true);
    CHECK(init["result"]["agentInfo"]["name"] == "agent");
}

TEST_CASE("unknown session ids receive -32002 with data.sessionId", "[agent][sessions]") {
    acp::agent::Handlers handlers;
    handlers.prompt = [](schema::PromptRequest, PromptContext context) {
        context.finish(schema::StopReason::end_turn);
    };
    AgentFixture f{std::move(handlers)};
    f.initialize();
    const auto unknown =
        f.request(1, "session/prompt", {{"sessionId", "nope"}, {"prompt", json::array()}});
    CHECK(unknown["error"]["code"] == -32002);
    CHECK(unknown["error"]["data"]["sessionId"] == "nope");

    CHECK(f.request(2, "session/new",
                    {{"cwd", "/"}, {"mcpServers", json::array()}})["result"]["sessionId"]
          == "s1");
    const auto ok =
        f.request(3, "session/prompt", {{"sessionId", "s1"}, {"prompt", json::array()}});
    CHECK(ok["result"]["stopReason"] == "end_turn");
}

TEST_CASE("session/cancel marks the prompt context and rejection becomes cancelled",
          "[agent][cancel]") {
    std::optional<PromptContext> kept;
    int cancels = 0;
    acp::agent::Handlers handlers;
    handlers.prompt = [&](schema::PromptRequest, PromptContext context) {
        context.on_cancel([&] { ++cancels; });
        kept.emplace(std::move(context));
    };
    AgentFixture f{std::move(handlers)};
    f.initialize();
    f.request(1, "session/new", {{"cwd", "/"}, {"mcpServers", json::array()}});
    f.client->send(json{{"jsonrpc", "2.0"},
                        {"id", 2},
                        {"method", "session/prompt"},
                        {"params", {{"sessionId", "s1"}, {"prompt", json::array()}}}}
                       .dump());
    f.run();
    REQUIRE(kept.has_value());
    CHECK_FALSE(kept->cancelled());
    REQUIRE(kept->update(schema::AgentMessageChunk{{.content = acp::text("working")}}).has_value());

    f.client->send(R"({"jsonrpc":"2.0","method":"session/cancel","params":{"sessionId":"s1"}})");
    f.run();
    CHECK(kept->cancelled());
    CHECK(cancels == 1);

    // REQ-ACP-14: rejeitar depois do cancelamento responde stopReason cancelled.
    kept->reject(acp::rpc::RpcError{.code = -32603, .message = "aborted"});
    f.run();
    auto out = f.client->take();
    REQUIRE(out.size() == 2);
    CHECK(out[0]["method"] == "session/update");
    CHECK(out[1]["id"] == 2);
    CHECK(out[1]["result"]["stopReason"] == "cancelled");
}

TEST_CASE("$/cancel_request for a prompt also cancels the context", "[agent][cancel]") {
    std::optional<PromptContext> kept;
    acp::agent::Handlers handlers;
    handlers.prompt = [&](schema::PromptRequest, PromptContext context) {
        kept.emplace(std::move(context));
    };
    AgentFixture f{std::move(handlers)};
    f.initialize();
    f.request(1, "session/new", {{"cwd", "/"}, {"mcpServers", json::array()}});
    f.client->send(json{{"jsonrpc", "2.0"},
                        {"id", 7},
                        {"method", "session/prompt"},
                        {"params", {{"sessionId", "s1"}, {"prompt", json::array()}}}}
                       .dump());
    f.run();
    f.client->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":7}})");
    f.run();
    REQUIRE(kept->cancelled());
    kept.reset(); // abandono depois do cancelamento: responde cancelled
    f.run();
    CHECK(f.client->take().back()["result"]["stopReason"] == "cancelled");
}

TEST_CASE("calls to the client respect client capabilities", "[agent][connection]") {
    AgentFixture f{acp::agent::Handlers{}};
    f.initialize(json{{"fs", {{"readTextFile", true}}}});
    auto connection = f.connector->connection();
    CHECK(connection.initialized());
    std::optional<acp::core::ErrorKind> write_error;
    const auto before = f.link->bytes_written(MemorySide::first);
    connection.write_text_file(schema::WriteTextFileRequest{.session_id = schema::SessionId{"s1"},
                                                            .path = "/a",
                                                            .content = "x"},
                               [&](acp::core::Result<schema::WriteTextFileResponse> result) {
                                   write_error = result.error().kind;
                               });
    f.run();
    CHECK(write_error == acp::core::ErrorKind::unsupported);
    CHECK(f.link->bytes_written(MemorySide::first) == before);

    connection.read_text_file(
        schema::ReadTextFileRequest{.session_id = schema::SessionId{"s1"}, .path = "/a"},
        [](acp::core::Result<schema::ReadTextFileResponse>) {});
    f.run();
    CHECK(f.client->take().back()["method"] == "fs/read_text_file");
}

TEST_CASE("calls to the client after the agent is gone complete with closed",
          "[agent][connection]") {
    AgentFixture f{acp::agent::Handlers{}};
    f.initialize(json{{"fs", {{"readTextFile", true}}}, {"terminal", true}});
    auto connection = f.connector->connection();
    f.connector.reset();
    f.run();
    std::optional<acp::core::ErrorKind> read_error;
    std::optional<acp::core::ErrorKind> permission_error;
    connection.read_text_file(
        schema::ReadTextFileRequest{.session_id = schema::SessionId{"s1"}, .path = "/a"},
        [&](acp::core::Result<schema::ReadTextFileResponse> result) {
            read_error = result.error().kind;
        });
    (void)connection.request_permission(
        schema::RequestPermissionRequest{},
        [&](acp::core::Result<schema::RequestPermissionResponse> result) {
            permission_error = result.error().kind;
        });
    CHECK_FALSE(read_error.has_value()); // nunca dentro da chamada (REQ-LIFE-3)
    f.run();
    CHECK(read_error == acp::core::ErrorKind::closed);
    CHECK(permission_error == acp::core::ErrorKind::closed);
}
