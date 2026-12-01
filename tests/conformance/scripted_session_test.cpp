// AT-17 e T4.7: o cliente mínimo conversa com uma sessão gravada reproduzida pelo scripted_peer.

#include "acp/acp.hpp"

#include "../../examples/minimal_client/minimal_client.hpp"
#include "support/manual_executor.hpp"
#include "support/scripted_peer.hpp"
#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <memory>
#include <optional>
#include <utility>

TEST_CASE("minimal client completes a recorded agent session", "[conformance][client]") {
    auto script =
        acp::test::load_script(std::filesystem::path{ACP_FIXTURES_DIR} / "agent_session.jsonl");
    REQUIRE(script.has_value());

    acp::test::ManualExecutor executor;
    auto pair = acp::transport::MemoryTransport::make_pair();
    acp::test::ScriptedPeer agent{std::move(pair.second), std::move(*script)};

    std::optional<acp::examples::MinimalClientResult> result;
    auto client = acp::examples::run_minimal_client(
        std::move(pair.first), executor.executor(), "/work", "What is 2+2?",
        [&](const acp::examples::MinimalClientResult& r) { result = r; });
    agent.start();
    acp::test::drive(*pair.link, executor);

    for (const auto& failure : agent.failures()) {
        UNSCOPED_INFO(failure);
    }
    CHECK(agent.failures().empty());
    CHECK(agent.finished());
    REQUIRE(result.has_value());
    CHECK_FALSE(result->error.has_value());
    CHECK(result->agent_name == "recorded-agent");
    CHECK(result->reply == "2 + 2 = 4");
    CHECK(result->stop_reason == acp::schema::StopReason::end_turn);

    const auto& state = client->session->state();
    CHECK(state.available_commands.size() == 1);
    CHECK(state.usage->used == 1200U);
    CHECK(state.modes->available_modes.size() == 2);
    CHECK(state.timeline.size() == 2); // pensamento + mensagem; o subagente não entra
}
