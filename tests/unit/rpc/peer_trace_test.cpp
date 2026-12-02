// REQ-RPC-10 e 11: Tracer passivo e API não tipada de extensão.

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

using acp::core::RawJson;
using acp::core::Result;
using acp::rpc::PeerOptions;
using acp::rpc::Responder;
using acp::rpc::TraceDirection;
using acp::rpc::TraceEvent;
using acp::rpc::TraceKind;
using acp::test::PeerFixture;
using acp::test::raw;

namespace {

struct Seen {
    TraceDirection direction;
    TraceKind kind;
    std::string method;
    std::string content;
    std::uint64_t sequence;
};

} // namespace

TEST_CASE("tracer observes structure without content by default", "[rpc][peer][trace]") {
    std::vector<Seen> seen;
    PeerFixture f{PeerOptions{.tracer = [&](const TraceEvent& e) {
        seen.push_back(
            {e.direction, e.kind, std::string{e.method}, std::string{e.content}, e.sequence});
    }}};
    REQUIRE(f.peer->notify(acp::test::note_method, acp::test::Text{"secret"}).has_value());
    f.remote->send(R"({"jsonrpc":"2.0","id":7,"result":{}})");
    f.run();
    REQUIRE(seen.size() == 2);
    CHECK(seen[0].direction == TraceDirection::outbound);
    CHECK(seen[0].kind == TraceKind::notification);
    CHECK(seen[0].method == "test/note");
    CHECK(seen[0].content.empty());
    CHECK(seen[1].kind == TraceKind::unknown_response);
    CHECK(seen[1].sequence > seen[0].sequence);
}

TEST_CASE("tracer receives content only when enabled", "[rpc][peer][trace]") {
    std::vector<std::string> contents;
    PeerFixture f{
        PeerOptions{.tracer = [&](const TraceEvent& e) { contents.emplace_back(e.content); },
                    .trace_content = true}};
    REQUIRE(f.peer->notify(acp::test::note_method, acp::test::Text{"visible"}).has_value());
    REQUIRE(contents.size() == 1);
    CHECK(contents[0].find("visible") != std::string::npos);
}

TEST_CASE("a throwing tracer does not change the flow", "[rpc][peer][trace]") {
    PeerFixture f{PeerOptions{.tracer = [](const TraceEvent&) { throw std::runtime_error("x"); }}};
    f.peer->on_request(acp::test::echo_method,
                       [](acp::test::Text p, Responder<acp::test::Text> r) { r.resolve(p); });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["result"]["text"] == "x");
}

TEST_CASE("call_raw and notify_raw handle extension methods", "[rpc][peer][raw]") {
    PeerFixture f;
    std::optional<Result<RawJson>> outcome;
    f.peer->call_raw("_vendor/ping", raw({{"n", 1}}),
                     [&](Result<RawJson> r) { outcome = std::move(r); });
    REQUIRE(f.peer->notify_raw("_vendor/note", raw({{"k", "v"}})).has_value());
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 2);
    CHECK(out[0]["method"] == "_vendor/ping");
    CHECK(out[0]["params"]["n"] == 1);
    CHECK(out[1]["method"] == "_vendor/note");
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"pong":true}})");
    f.run();
    REQUIRE(outcome.has_value());
    CHECK((*outcome)->text() == R"({"pong":true})");
}

TEST_CASE("fallback handlers receive unregistered methods", "[rpc][peer][raw]") {
    PeerFixture f;
    std::vector<std::string> notes;
    f.peer->on_request_fallback([](std::string method, RawJson params, Responder<RawJson> r) {
        if (method.starts_with("_")) {
            r.resolve(params);
        } else {
            r.reject({.code = acp::rpc::error_code::method_not_found, .message = "nope"});
        }
    });
    f.peer->on_notification_fallback(
        [&](std::string method, RawJson /*params*/) { notes.push_back(method); });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"_x/echo","params":{"a":1}})");
    f.remote->send(R"({"jsonrpc":"2.0","id":2,"method":"other"})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"_x/note"})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 2);
    CHECK(out[0]["result"]["a"] == 1);
    CHECK(out[1]["error"]["code"] == -32601);
    CHECK(notes == std::vector<std::string>{"_x/note"});
}

TEST_CASE("tracer receives inbound content when enabled", "[rpc][peer][trace]") {
    std::vector<Seen> seen;
    PeerFixture f{PeerOptions{.tracer =
                                  [&](const TraceEvent& e) {
                                      seen.push_back({e.direction, e.kind, std::string{e.method},
                                                      std::string{e.content}, e.sequence});
                                  },
                              .trace_content = true}};
    f.peer->on_request(acp::test::echo_method,
                       [](acp::test::Text p, Responder<acp::test::Text> r) { r.resolve(p); });
    f.peer->on_notification(acp::test::note_method, [](acp::test::Text /*params*/) {});
    std::optional<Result<acp::test::Text>> reply;
    f.peer->call(acp::test::echo_method, acp::test::Text{"out"},
                 [&](Result<acp::test::Text> r) { reply = std::move(r); });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"req-in"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"note-in"}})");
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":"resp-in"}})");
    f.run();
    REQUIRE(reply.has_value());
    const auto inbound = [&](TraceKind kind) -> std::string {
        for (const auto& s : seen) {
            if (s.direction == TraceDirection::inbound && s.kind == kind) {
                return s.content;
            }
        }
        return {};
    };
    CHECK(inbound(TraceKind::request).find("req-in") != std::string::npos);
    CHECK(inbound(TraceKind::notification).find("note-in") != std::string::npos);
    CHECK(inbound(TraceKind::response).find("resp-in") != std::string::npos);
}

TEST_CASE("tracer omits inbound content by default", "[rpc][peer][trace]") {
    std::vector<Seen> seen;
    PeerFixture f{PeerOptions{.tracer = [&](const TraceEvent& e) {
        seen.push_back(
            {e.direction, e.kind, std::string{e.method}, std::string{e.content}, e.sequence});
    }}};
    f.peer->on_notification(acp::test::note_method, [](acp::test::Text /*params*/) {});
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"secret"}})");
    f.run();
    REQUIRE_FALSE(seen.empty());
    for (const auto& s : seen) {
        CHECK(s.content.empty());
    }
}
