// AT-9: limites observáveis (REQ-CORE-6, REQ-TRN-8).

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <optional>
#include <string>
#include <vector>

using acp::core::ErrorKind;
using acp::core::Limits;
using acp::core::Result;
using acp::rpc::PeerOptions;
using acp::rpc::Responder;
using acp::test::PeerFixture;
using acp::test::Text;

TEST_CASE("full outbound queue fails call and notify locally", "[rpc][peer][limits]") {
    PeerFixture f{PeerOptions{.limits = Limits{.max_outbound_queue_bytes = 100}}};
    std::optional<Result<Text>> outcome;
    // Sem pump, os bytes ficam na fila do transporte.
    f.peer->call(acp::test::echo_method, Text{std::string(200, 'x')},
                 [&](Result<Text> r) { outcome = std::move(r); });
    f.executor.run_all();
    REQUIRE(outcome.has_value());
    CHECK(outcome->error().kind == ErrorKind::limit_exceeded);
    CHECK(f.peer->notify(acp::test::note_method, Text{std::string(200, 'x')}).error().kind
          == ErrorKind::limit_exceeded);
    CHECK(f.peer->notify(acp::test::note_method, Text{"small"}).has_value());
}

TEST_CASE("too many pending calls fail locally", "[rpc][peer][limits]") {
    PeerFixture f{PeerOptions{.limits = Limits{.max_pending_calls = 2}}};
    std::vector<ErrorKind> failures;
    for (int i = 0; i < 3; ++i) {
        f.peer->call(acp::test::echo_method, Text{"x"}, [&](Result<Text> r) {
            failures.push_back(r ? ErrorKind::invalid_state : r.error().kind);
        });
    }
    f.executor.run_all();
    CHECK(failures == std::vector<ErrorKind>{ErrorKind::limit_exceeded});
}

TEST_CASE("too many inflight requests answer -32603 overloaded", "[rpc][peer][limits]") {
    PeerFixture f{PeerOptions{.limits = Limits{.max_inflight_requests = 1}}};
    std::vector<Responder<Text>> kept;
    f.peer->on_request(acp::test::echo_method, [&](Text /*params*/, Responder<Text> responder) {
        kept.push_back(std::move(responder));
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"a"}})");
    f.remote->send(R"({"jsonrpc":"2.0","id":2,"method":"test/echo","params":{"text":"b"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["id"] == 2);
    CHECK(out[0]["error"]["code"] == -32603);
    CHECK(out[0]["error"]["data"]["reason"] == "overloaded");
    CHECK(kept.size() == 1);
}

TEST_CASE("JSON deeper than the limit is an invalid message", "[rpc][peer][limits]") {
    PeerFixture f{PeerOptions{.limits = Limits{.max_json_depth = 4}}};
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"m","params":{"a":[[[[1]]]]}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["error"]["code"] == -32600);
}

TEST_CASE("too many stray lines close the connection", "[rpc][peer][limits]") {
    PeerFixture f{PeerOptions{.limits = Limits{.max_stray_lines = 2},
                              .stray_line_policy = acp::rpc::StrayLinePolicy::ignore}};
    std::optional<acp::core::Error> reason;
    f.peer->on_closed([&](acp::core::Error error) { reason = std::move(error); });
    f.remote->send("a");
    f.remote->send("b");
    f.run();
    CHECK(f.peer->is_open());
    f.remote->send("c");
    f.run();
    CHECK_FALSE(f.peer->is_open());
    REQUIRE(reason.has_value());
    CHECK(reason->kind == ErrorKind::limit_exceeded);
}

TEST_CASE("oversized frame closes the connection", "[rpc][peer][limits]") {
    PeerFixture f{PeerOptions{.limits = Limits{.max_frame_bytes = 64}}};
    std::optional<acp::core::Error> reason;
    f.peer->on_closed([&](acp::core::Error error) { reason = std::move(error); });
    f.remote->send(R"({"jsonrpc":"2.0","method":"m","params":{"x":")" + std::string(100, 'y')
                   + "\"}}");
    f.run();
    CHECK_FALSE(f.peer->is_open());
    REQUIRE(reason.has_value());
    CHECK(reason->kind == ErrorKind::limit_exceeded);
}
