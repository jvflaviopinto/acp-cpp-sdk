// REQ-RPC-8 e 9: $/cancel_request nos dois sentidos.

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

using acp::core::ErrorKind;
using acp::core::Result;
using acp::rpc::Responder;
using acp::rpc::RpcError;
using acp::test::PeerFixture;
using acp::test::Text;

TEST_CASE("cancel sends $/cancel_request and keeps the call pending", "[rpc][peer][cancel]") {
    PeerFixture f;
    std::optional<Result<Text>> outcome;
    auto handle = f.peer->call(acp::test::echo_method, Text{"x"},
                               [&](Result<Text> r) { outcome = std::move(r); });
    f.run();
    (void)f.remote->take();
    handle.cancel();
    handle.cancel(); // idempotente
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["method"] == "$/cancel_request");
    CHECK(out[0]["params"]["requestId"] == 1);
    CHECK(handle.pending());
    CHECK_FALSE(outcome.has_value());

    f.remote->send(
        R"({"jsonrpc":"2.0","id":1,"error":{"code":-32800,"message":"Request cancelled"}})");
    f.run();
    REQUIRE(outcome.has_value());
    CHECK(outcome->error().kind == ErrorKind::cancelled);
    CHECK(outcome->error().code == -32800);
}

TEST_CASE("cancelled call may still complete with a result", "[rpc][peer][cancel]") {
    PeerFixture f;
    std::optional<Result<Text>> outcome;
    auto handle = f.peer->call(acp::test::echo_method, Text{"x"},
                               [&](Result<Text> r) { outcome = std::move(r); });
    handle.cancel();
    f.run();
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":"done anyway"}})");
    f.run();
    REQUIRE(outcome.has_value());
    CHECK((*outcome)->text == "done anyway");
}

TEST_CASE("inbound cancel signals the responder and on_cancel", "[rpc][peer][cancel]") {
    PeerFixture f;
    std::optional<Responder<Text>> kept;
    int cancels = 0;
    f.peer->on_request(acp::test::echo_method, [&](Text /*params*/, Responder<Text> responder) {
        responder.on_cancel([&] { ++cancels; });
        kept = std::move(responder);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":"r1","method":"test/echo","params":{"text":"x"}})");
    f.run();
    REQUIRE(kept.has_value());
    CHECK_FALSE(kept->cancel_requested());

    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":"r1"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":"r1"}})");
    f.run();
    CHECK(kept->cancel_requested());
    CHECK(cancels == 1);

    // O handler decide a resposta.
    kept->reject(RpcError{.code = acp::rpc::error_code::request_cancelled, .message = "cancelled"});
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["error"]["code"] == -32800);
}

TEST_CASE("on_cancel registered after the cancel runs through the executor",
          "[rpc][peer][cancel]") {
    PeerFixture f;
    std::optional<Responder<Text>> kept;
    f.peer->on_request(acp::test::echo_method, [&](Text /*params*/, Responder<Text> responder) {
        kept = std::move(responder);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":1}})");
    f.run();
    int cancels = 0;
    kept->on_cancel([&] { ++cancels; });
    CHECK(cancels == 0);
    f.run();
    CHECK(cancels == 1);
}

TEST_CASE("cancel for an unknown or answered id is ignored", "[rpc][peer][cancel]") {
    PeerFixture f;
    f.peer->on_request(acp::test::echo_method,
                       [](Text params, Responder<Text> responder) { responder.resolve(params); });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.run();
    (void)f.remote->take();
    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":1}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":99}})");
    f.run();
    CHECK(f.remote->take().empty());
    CHECK(f.peer->is_open());
}

TEST_CASE("dismiss after cancel writes nothing and frees the id", "[rpc][peer][cancel]") {
    PeerFixture f;
    std::optional<Responder<Text>> kept;
    f.peer->on_request(acp::test::echo_method, [&](Text params, Responder<Text> responder) {
        if (params.text == "again") {
            responder.resolve(Text{"second"});
            return;
        }
        REQUIRE(responder.id().has_value());
        CHECK(responder.id()->to_string() == "7");
        kept = std::move(responder);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":7,"method":"test/echo","params":{"text":"x"}})");
    f.run();
    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":7}})");
    f.run();
    REQUIRE(kept.has_value());
    CHECK(kept->cancel_requested());

    kept->dismiss();
    CHECK(kept->completed());
    kept->resolve(Text{"late"}); // sem efeito depois do dismiss
    kept.reset();                // nem o abandono responde -32603
    f.run();
    CHECK(f.remote->take().empty());

    // O ID voltou a ficar livre: a mesma requisição não é recusada como duplicada.
    f.remote->send(R"({"jsonrpc":"2.0","id":7,"method":"test/echo","params":{"text":"again"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["result"]["text"] == "second");
}

TEST_CASE("dismiss after a response has no effect", "[rpc][peer][cancel]") {
    PeerFixture f;
    f.peer->on_request(acp::test::echo_method, [](Text /*params*/, Responder<Text> responder) {
        responder.resolve(Text{"done"});
        responder.dismiss();
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["result"]["text"] == "done");
}

TEST_CASE("dismiss on an empty responder is a no-op", "[rpc][peer][cancel]") {
    Responder<Text> empty;
    empty.dismiss();
    CHECK_FALSE(empty.id().has_value());
}

TEST_CASE("throwing on_cancel registered after the cancel is contained", "[rpc][peer][cancel]") {
    std::vector<acp::rpc::TraceKind> kinds;
    PeerFixture f{acp::rpc::PeerOptions{
        .tracer = [&](const acp::rpc::TraceEvent& e) { kinds.push_back(e.kind); }}};
    std::optional<Responder<Text>> kept;
    f.peer->on_request(acp::test::echo_method, [&](Text /*params*/, Responder<Text> responder) {
        kept = std::move(responder);
    });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"$/cancel_request","params":{"requestId":1}})");
    f.run();
    kept->on_cancel([] { throw std::runtime_error("on_cancel"); });
    REQUIRE_NOTHROW(f.run());
    CHECK(std::ranges::find(kinds, acp::rpc::TraceKind::callback_exception) != kinds.end());
    kept->resolve(Text{"done"});
    f.run();
    auto out = f.remote->take();
    REQUIRE(out.size() == 1);
    CHECK(out[0]["result"]["text"] == "done");
}
