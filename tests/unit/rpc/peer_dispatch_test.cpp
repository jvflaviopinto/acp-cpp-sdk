// AT-7 e tabela da seção 6.3: Responder e respostas automáticas.

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using acp::rpc::Responder;
using acp::rpc::RpcError;
using acp::test::PeerFixture;
using acp::test::Text;

TEST_CASE("handler resolves a request", "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.peer->on_request(acp::test::echo_method, [](Text params, Responder<Text> responder) {
        responder.resolve(Text{params.text + "!"});
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":"a","method":"test/echo","params":{"text":"hi"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["id"] == "a");
    CHECK(out[0]["result"]["text"] == "hi!");
}

TEST_CASE("only the first completion has effect", "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.peer->on_request(acp::test::echo_method, [](Text /*params*/, Responder<Text> responder) {
        responder.resolve(Text{"one"});
        CHECK(responder.completed());
        responder.resolve(Text{"two"});
        responder.reject(RpcError{.code = -32603, .message = "x"});
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"hi"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["result"]["text"] == "one");
}

TEST_CASE("abandoned responder answers -32603", "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.peer->on_request(acp::test::echo_method,
                       [](Text /*params*/, Responder<Text> /*responder*/) {});
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"hi"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["error"]["code"] == -32603);
}

TEST_CASE("responder does not write after close", "[rpc][peer][dispatch]") {
    PeerFixture f;
    std::optional<Responder<Text>> kept;
    f.peer->on_request(acp::test::echo_method, [&](Text /*params*/, Responder<Text> responder) {
        kept = std::move(responder);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"hi"}})");
    f.run();
    REQUIRE(kept.has_value());
    f.peer->close();
    kept->resolve(Text{"late"});
    kept.reset();
    f.run();
    CHECK(f.remote->take().empty());
}

TEST_CASE("unknown request receives -32601 and unknown notification is ignored",
          "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.remote->send(R"({"jsonrpc":"2.0","id":9,"method":"nope"})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"nope"})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["id"] == 9);
    CHECK(out[0]["error"]["code"] == -32601);
}

TEST_CASE("params that do not decode receive -32602 with the path", "[rpc][peer][dispatch]") {
    PeerFixture f;
    bool called = false;
    f.peer->on_request(acp::test::echo_method,
                       [&](Text /*params*/, Responder<Text> /*responder*/) { called = true; });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":42}})");
    f.remote->send(R"({"jsonrpc":"2.0","id":2,"method":"test/echo","params":[1]})");
    f.run();
    CHECK_FALSE(called);
    auto out = f.remote->take();
    REQUIRE(out.size() == 2);
    CHECK(out[0]["error"]["code"] == -32602);
    CHECK(out[0]["error"]["data"]["path"] == "/text");
    CHECK(out[0]["error"].dump().find("42") == std::string::npos); // sem o valor (REQ-ERR-1)
    CHECK(out[1]["error"]["code"] == -32602);
}

TEST_CASE("handler that throws answers -32603 and the peer continues", "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.peer->on_request(acp::test::echo_method, [](Text params, Responder<Text> responder) {
        if (params.text == "boom") {
            throw std::runtime_error("boom");
        }
        responder.resolve(params);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"boom"}})");
    f.remote->send(R"({"jsonrpc":"2.0","id":2,"method":"test/echo","params":{"text":"ok"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 2);
    CHECK(out[0]["error"]["code"] == -32603);
    CHECK(out[1]["result"]["text"] == "ok");
    CHECK(f.peer->is_open());
}

TEST_CASE("invalid envelopes and batches receive -32600", "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.remote->send(R"({"id":5,"method":"m"})");
    f.remote->send(R"([{"jsonrpc":"2.0","id":1,"method":"m"}])");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 2);
    CHECK(out[0]["error"]["code"] == -32600);
    CHECK(out[0]["id"] == 5);
    CHECK(out[1]["error"]["code"] == -32600);
    CHECK(out[1]["id"].is_null());
}

TEST_CASE("stray line policy reply_parse_error answers -32700 with null id",
          "[rpc][peer][dispatch]") {
    PeerFixture f;
    f.remote->send("not json");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["error"]["code"] == -32700);
    CHECK(out[0]["id"].is_null());
    CHECK(f.peer->is_open());
}

TEST_CASE("stray line policy ignore only reports", "[rpc][peer][dispatch]") {
    PeerFixture f{acp::rpc::PeerOptions{.stray_line_policy = acp::rpc::StrayLinePolicy::ignore}};
    f.remote->send("[debug] starting agent");
    f.run();
    CHECK(f.remote->take().empty());
    CHECK(f.peer->is_open());
}

TEST_CASE("notification handler receives decoded params", "[rpc][peer][dispatch]") {
    PeerFixture f;
    std::vector<std::string> seen;
    f.peer->on_notification(acp::test::note_method,
                            [&](Text params) { seen.push_back(params.text); });
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"a"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":1}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"b"}})");
    f.run();
    CHECK(seen == std::vector<std::string>{"a", "b"});
    CHECK(f.remote->take().empty());
}

TEST_CASE("notify sends a notification", "[rpc][peer][dispatch]") {
    PeerFixture f;
    REQUIRE(f.peer->notify(acp::test::note_method, Text{"n"}).has_value());
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["method"] == "test/note");
    CHECK_FALSE(out[0].contains("id"));
    f.peer->close();
    CHECK(f.peer->notify(acp::test::note_method, Text{"n"}).error().kind
          == acp::core::ErrorKind::closed);
}

TEST_CASE("request and notification run through the executor", "[rpc][peer][dispatch]") {
    PeerFixture f;
    int handled = 0;
    f.peer->on_request(acp::test::echo_method, [&](Text params, Responder<Text> responder) {
        ++handled;
        responder.resolve(params);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.link->pump();
    CHECK(handled == 0);
    CHECK(f.executor.pending() == 1);
    f.executor.run_all();
    CHECK(handled == 1);
}
