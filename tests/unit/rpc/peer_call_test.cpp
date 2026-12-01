// AT-5: cada caminho de conclusão roda o callback exatamente uma vez; resposta duplicada é
// ignorada. REQ-LIFE-3: nenhum callback roda dentro da chamada.

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <optional>
#include <vector>

using acp::core::ErrorKind;
using acp::core::Result;
using acp::test::PeerFixture;
using acp::test::Text;
using acp::transport::MemorySide;

namespace {

struct Outcome {
    int calls = 0;
    std::optional<Result<Text>> last;
};

acp::core::Callback<void(Result<Text>)> record(Outcome& outcome) {
    return [&outcome](Result<Text> result) {
        ++outcome.calls;
        outcome.last = std::move(result);
    };
}

} // namespace

TEST_CASE("call sends a request and completes with the response", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    auto handle = f.peer->call(acp::test::echo_method, Text{"hi"}, record(outcome));
    CHECK(handle.id() == 1);
    CHECK(handle.pending());
    f.run();
    auto sent = f.remote->take();
    REQUIRE(sent.size() == 1);
    CHECK(sent[0]["method"] == "test/echo");
    CHECK(sent[0]["params"]["text"] == "hi");
    CHECK(sent[0]["id"] == 1);

    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":"back"}})");
    f.run();
    REQUIRE(outcome.calls == 1);
    REQUIRE(outcome.last->has_value());
    CHECK((*outcome.last)->text == "back");
    CHECK_FALSE(handle.pending());

    // Resposta duplicada ou atrasada não dispara novo callback.
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":"again"}})");
    f.run();
    CHECK(outcome.calls == 1);
}

TEST_CASE("ids grow from 1", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome a;
    Outcome b;
    CHECK(f.peer->call(acp::test::echo_method, Text{"a"}, record(a)).id() == 1);
    CHECK(f.peer->call(acp::test::echo_method, Text{"b"}, record(b)).id() == 2);
}

TEST_CASE("remote error preserves code, message and data", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    f.run();
    f.remote->send(
        R"({"jsonrpc":"2.0","id":1,"error":{"code":-32099,"message":"custom","data":{"k":1}}})");
    f.run();
    REQUIRE(outcome.calls == 1);
    const auto& error = outcome.last->error();
    CHECK(error.kind == ErrorKind::remote);
    CHECK(error.code == -32099);
    CHECK(error.message == "custom");
    CHECK(error.data->text() == R"({"k":1})");
}

TEST_CASE("result that does not decode completes with invalid_message", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    f.run();
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":5}})");
    f.run();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::invalid_message);
}

TEST_CASE("send failure completes through the executor", "[rpc][peer][call]") {
    PeerFixture f;
    f.link->set_write_error(MemorySide::first,
                            acp::core::Error{.kind = ErrorKind::transport, .message = "broken"});
    Outcome outcome;
    auto handle = f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    CHECK(outcome.calls == 0); // nunca dentro da chamada
    CHECK_FALSE(handle.pending());
    f.executor.run_all();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::transport);
}

TEST_CASE("call before start fails with invalid_state", "[rpc][peer][call]") {
    PeerFixture f{{}, /*start=*/false};
    Outcome outcome;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    CHECK(outcome.calls == 0);
    f.executor.run_all();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::invalid_state);
}

TEST_CASE("abandon completes with cancelled and ignores the late response", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    auto handle = f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    f.run();
    handle.abandon();
    CHECK(outcome.calls == 0);
    f.run();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::cancelled);
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":"late"}})");
    f.run();
    CHECK(outcome.calls == 1);
    handle.abandon();
    f.run();
    CHECK(outcome.calls == 1);
}

TEST_CASE("EOF completes pending calls with closed", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    f.run();
    f.remote->close();
    f.run();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::closed);
    CHECK_FALSE(f.peer->is_open());
}

TEST_CASE("close completes pending calls once", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    f.peer->close();
    f.peer->close();
    CHECK(outcome.calls == 0);
    f.run();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::closed);

    Outcome after;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(after));
    f.run();
    REQUIRE(after.calls == 1);
    CHECK(after.last->error().kind == ErrorKind::closed);
}

TEST_CASE("destroying the peer completes pending calls", "[rpc][peer][call]") {
    PeerFixture f;
    Outcome outcome;
    f.peer->call(acp::test::echo_method, Text{"x"}, record(outcome));
    f.run();
    f.peer.reset();
    CHECK(outcome.calls == 0);
    f.run();
    REQUIRE(outcome.calls == 1);
    CHECK(outcome.last->error().kind == ErrorKind::closed);
}

TEST_CASE("pending calls complete in ascending id order on close", "[rpc][peer][call]") {
    PeerFixture f;
    std::vector<int> order;
    for (int i = 1; i <= 3; ++i) {
        f.peer->call(acp::test::echo_method, Text{"x"},
                     [&order, i](Result<Text> /*result*/) { order.push_back(i); });
    }
    bool closed_seen = false;
    f.peer->on_closed([&](acp::core::Error /*reason*/) {
        CHECK(order.size() == 3); // on_closed por último
        closed_seen = true;
    });
    f.peer->close();
    f.run();
    CHECK(order == std::vector<int>{1, 2, 3});
    CHECK(closed_seen);
}
