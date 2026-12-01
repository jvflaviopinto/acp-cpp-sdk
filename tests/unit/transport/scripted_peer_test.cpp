#include "support/scripted_peer.hpp"

#include "acp/transport/memory_transport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <span>
#include <string>
#include <string_view>
#include <utility>

using acp::test::ScriptedPeer;
using acp::test::ScriptLine;
using acp::transport::MemoryTransport;

namespace {

struct Sink final : acp::transport::TransportEvents {
    std::string bytes;
    void on_bytes(std::span<const std::byte> chunk) override {
        bytes.append(reinterpret_cast<const char*>(chunk.data()), chunk.size());
    }
    void on_eof() override {}
    void on_error(acp::core::Error /*error*/) override {}
};

constexpr std::string_view script = R"(# roteiro de exemplo
> {"jsonrpc":"2.0","method":"hello"}
< {"jsonrpc":"2.0","id":"*","result":{"ok":true}}

> {"jsonrpc":"2.0","method":"bye"}
)";

} // namespace

TEST_CASE("parse_script reads directions and skips comments", "[transport][scripted_peer]") {
    auto lines = acp::test::parse_script(script);
    REQUIRE(lines.has_value());
    REQUIRE(lines->size() == 3);
    CHECK((*lines)[0].direction == ScriptLine::Direction::send);
    CHECK((*lines)[1].direction == ScriptLine::Direction::expect);
    CHECK((*lines)[1].line_number == 3);

    CHECK_FALSE(acp::test::parse_script("? {}").has_value());
    CHECK_FALSE(acp::test::parse_script("< {").has_value());
    CHECK(acp::test::parse_script("> raw log line").has_value());
}

TEST_CASE("json_mismatch compares values with wildcards", "[transport][scripted_peer]") {
    CHECK(acp::test::json_mismatch(R"({"a":1,"b":"*"})", R"({"b":[1],"a":1.0})").empty());
    CHECK_FALSE(acp::test::json_mismatch(R"({"a":1})", R"({"a":2})").empty());
    CHECK_FALSE(acp::test::json_mismatch(R"({"a":1})", R"({"a":1,"b":2})").empty());
    CHECK_FALSE(acp::test::json_mismatch(R"({"a":1})", R"({})").empty());
    CHECK_FALSE(acp::test::json_mismatch(R"([1,2])", R"([1])").empty());
}

TEST_CASE("scripted peer sends, expects and replies in order", "[transport][scripted_peer]") {
    auto pair = MemoryTransport::make_pair();
    auto lines = acp::test::parse_script(script);
    REQUIRE(lines.has_value());
    ScriptedPeer peer{std::move(pair.second), std::move(*lines)};
    Sink sink;
    pair.first->start(sink);
    peer.start();
    pair.link->pump();
    CHECK(sink.bytes == "{\"jsonrpc\":\"2.0\",\"method\":\"hello\"}\n");
    CHECK_FALSE(peer.finished());

    REQUIRE(pair.first
                ->write(R"({"jsonrpc":"2.0","id":7,"result":{"ok":true}})"
                        "\n")
                .has_value());
    pair.link->pump();
    CHECK(peer.failures().empty());
    CHECK(peer.finished());
    CHECK(sink.bytes.ends_with("{\"jsonrpc\":\"2.0\",\"method\":\"bye\"}\n"));
}

TEST_CASE("scripted peer reports divergences", "[transport][scripted_peer]") {
    auto pair = MemoryTransport::make_pair();
    auto lines = acp::test::parse_script(R"(< {"id":1})");
    REQUIRE(lines.has_value());
    ScriptedPeer peer{std::move(pair.second), std::move(*lines)};
    Sink sink;
    pair.first->start(sink);
    peer.start();
    REQUIRE(pair.first->write("{\"id\":2}\n{\"extra\":true}\n").has_value());
    pair.link->pump();
    REQUIRE(peer.failures().size() == 2);
    CHECK(peer.failures()[0].find("/id") != std::string::npos);
}
