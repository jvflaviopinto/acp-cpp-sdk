// AT-6: destruição e fechamento dentro de callbacks (rodar sob ASan). AT-8: ordem de despacho.
// REQ-LIFE-5: close idempotente, on_closed uma vez e por último.

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

using acp::core::Result;
using acp::rpc::Responder;
using acp::test::PeerFixture;
using acp::test::Text;

TEST_CASE("destroying the peer inside done is safe", "[rpc][peer][lifecycle]") {
    PeerFixture f;
    int calls = 0;
    f.peer->call(acp::test::echo_method, Text{"a"}, [&](Result<Text> /*result*/) {
        ++calls;
        f.peer.reset();
    });
    f.peer->call(acp::test::echo_method, Text{"b"}, [&](Result<Text> result) {
        ++calls;
        CHECK(result.error().kind == acp::core::ErrorKind::closed);
    });
    f.run();
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"result":{"text":"x"}})");
    f.run();
    CHECK(calls == 2);
    CHECK_FALSE(f.peer.has_value());
}

TEST_CASE("destroying the peer inside a request handler is safe", "[rpc][peer][lifecycle]") {
    PeerFixture f;
    bool second = false;
    f.peer->on_request(acp::test::echo_method, [&](Text /*params*/, Responder<Text> responder) {
        f.peer.reset();
        responder.resolve(Text{"after destroy"}); // conexão fechada: não escreve
    });
    f.peer->on_notification(acp::test::note_method, [&](Text /*params*/) { second = true; });
    f.remote->send(R"({"jsonrpc":"2.0","id":1,"method":"test/echo","params":{"text":"x"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"x"}})");
    f.run();
    CHECK_FALSE(second); // nenhum evento depois do fechamento
    CHECK(f.remote->take().empty());
    CHECK(f.remote->eof());
}

TEST_CASE("destroying the peer inside on_closed is safe", "[rpc][peer][lifecycle]") {
    PeerFixture f;
    int closed = 0;
    f.peer->on_closed([&](acp::core::Error /*reason*/) {
        ++closed;
        f.peer.reset();
    });
    f.remote->close();
    f.run();
    CHECK(closed == 1);
    CHECK_FALSE(f.peer.has_value());
}

TEST_CASE("close inside a handler stops dispatch", "[rpc][peer][lifecycle]") {
    PeerFixture f;
    int notes = 0;
    int closed = 0;
    f.peer->on_notification(acp::test::note_method, [&](Text /*params*/) {
        ++notes;
        f.peer->close();
    });
    f.peer->on_closed([&](acp::core::Error reason) {
        ++closed;
        CHECK(reason.kind == acp::core::ErrorKind::closed);
    });
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"1"}})");
    f.remote->send(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"2"}})");
    f.run();
    CHECK(notes == 1);
    CHECK(closed == 1);
    f.peer->close();
    f.run();
    CHECK(closed == 1);
}

TEST_CASE("notification received before a response is delivered first", "[rpc][peer][lifecycle]") {
    PeerFixture f;
    std::vector<std::string> order;
    f.peer->on_notification(acp::test::note_method,
                            [&](Text params) { order.push_back("note:" + params.text); });
    f.peer->call(acp::test::echo_method, Text{"q"},
                 [&](Result<Text> result) { order.push_back("done:" + result->text); });
    f.run();
    // Os dois na mesma leitura.
    f.remote->send_raw(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"1"}})"
                       "\n"
                       R"({"jsonrpc":"2.0","id":1,"result":{"text":"r"}})"
                       "\n");
    f.run();
    CHECK(order == std::vector<std::string>{"note:1", "done:r"});
}

TEST_CASE("EOF with a partial fragment closes with invalid_message", "[rpc][peer][lifecycle]") {
    PeerFixture f;
    std::optional<acp::core::Error> reason;
    f.peer->on_closed([&](acp::core::Error error) { reason = std::move(error); });
    f.remote->send_raw(R"({"jsonrpc":"2.0","method":)");
    f.remote->close();
    f.run();
    REQUIRE(reason.has_value());
    CHECK(reason->kind == acp::core::ErrorKind::invalid_message);
}

TEST_CASE("is_open follows start and close", "[rpc][peer][lifecycle]") {
    PeerFixture f{{}, /*start=*/false};
    CHECK_FALSE(f.peer->is_open());
    f.peer->start();
    CHECK(f.peer->is_open());
    f.peer->close();
    CHECK_FALSE(f.peer->is_open());
}
