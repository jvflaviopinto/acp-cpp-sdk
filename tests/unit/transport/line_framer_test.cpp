// AT-3: entrega byte a byte, vários frames por leitura, CRLF, linha vazia, limite estourado,
// EOF com fragmento e custo linear.

#include "acp/transport/line_framer.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

using acp::core::ErrorKind;
using acp::transport::LineFramer;

namespace {

std::span<const std::byte> bytes(std::string_view text) {
    return std::as_bytes(std::span{text.data(), text.size()});
}

std::vector<std::string> feed_all(LineFramer& framer, std::string_view text) {
    std::vector<std::string> frames;
    REQUIRE(framer.feed(bytes(text), frames).has_value());
    return frames;
}

} // namespace

TEST_CASE("framer splits several frames in one read", "[transport][framer]") {
    LineFramer framer{1024};
    const auto frames = feed_all(framer, "{\"a\":1}\n{\"b\":2}\n[3]\n");
    CHECK(frames == std::vector<std::string>{"{\"a\":1}", "{\"b\":2}", "[3]"});
    CHECK(framer.buffered_bytes() == 0);
    CHECK(framer.finish().has_value());
}

TEST_CASE("framer joins a frame delivered byte by byte", "[transport][framer]") {
    LineFramer framer{1024};
    const std::string_view input = "{\"hello\":\"world\"}\n{\"x\":1}\n";
    std::vector<std::string> frames;
    for (const char ch : input) {
        REQUIRE(framer.feed(bytes(std::string_view{&ch, 1}), frames).has_value());
    }
    CHECK(frames == std::vector<std::string>{"{\"hello\":\"world\"}", "{\"x\":1}"});
}

TEST_CASE("framer strips trailing CR and ignores empty lines", "[transport][framer]") {
    LineFramer framer{1024};
    const auto frames = feed_all(framer, "\n\r\n{\"a\":1}\r\n\n\n[2]\r\n");
    CHECK(frames == std::vector<std::string>{"{\"a\":1}", "[2]"});
}

TEST_CASE("framer keeps a CR that is not at the end", "[transport][framer]") {
    LineFramer framer{1024};
    const auto frames = feed_all(framer, "a\rb\n");
    CHECK(frames == std::vector<std::string>{"a\rb"});
}

TEST_CASE("framer enforces the limit before accumulating the line", "[transport][framer]") {
    LineFramer framer{8};
    CHECK(feed_all(framer, "12345678\n") == std::vector<std::string>{"12345678"});
    CHECK(feed_all(framer, "12345678\r\n") == std::vector<std::string>{"12345678"});

    std::vector<std::string> frames;
    REQUIRE(framer.feed(bytes("1234"), frames).has_value());
    auto failed = framer.feed(bytes("567890123456789"), frames);
    REQUIRE_FALSE(failed.has_value());
    CHECK(failed.error().kind == ErrorKind::limit_exceeded);
    CHECK(framer.buffered_bytes() == 0);

    // Sem ressincronização: o framer continua falhando.
    auto again = framer.feed(bytes("ok\n"), frames);
    REQUIRE_FALSE(again.has_value());
    CHECK(again.error().kind == ErrorKind::limit_exceeded);
    CHECK(frames.empty());
    CHECK(framer.finish().error().kind == ErrorKind::limit_exceeded);
}

TEST_CASE("framer rejects a 9 byte line with limit 8 even with CR", "[transport][framer]") {
    LineFramer framer{8};
    std::vector<std::string> frames;
    auto failed = framer.feed(bytes("123456789\r\n"), frames);
    REQUIRE_FALSE(failed.has_value());
    CHECK(failed.error().kind == ErrorKind::limit_exceeded);
}

TEST_CASE("framer reports EOF with a pending fragment", "[transport][framer]") {
    LineFramer framer{1024};
    CHECK(feed_all(framer, "{\"a\":1}\n{\"incomplete\"") == std::vector<std::string>{"{\"a\":1}"});
    auto finished = framer.finish();
    REQUIRE_FALSE(finished.has_value());
    CHECK(finished.error().kind == ErrorKind::invalid_message);
}

TEST_CASE("framer accepts EOF after a complete line", "[transport][framer]") {
    LineFramer framer{1024};
    CHECK(feed_all(framer, "x\n").size() == 1);
    CHECK(framer.finish().has_value());
}

TEST_CASE("framer scans each byte at most twice", "[transport][framer]") {
    // Uma linha grande entregue em pedaços pequenos: uma busca ingênua desde o início do buffer
    // seria quadrática.
    LineFramer framer{1U << 20U};
    const std::string line(200000, 'x');
    std::vector<std::string> frames;
    std::size_t total = 0;
    for (std::size_t pos = 0; pos < line.size(); pos += 7) {
        const auto piece = std::string_view{line}.substr(pos, 7);
        REQUIRE(framer.feed(bytes(piece), frames).has_value());
        total += piece.size();
    }
    REQUIRE(framer.feed(bytes("\n"), frames).has_value());
    total += 1;
    REQUIRE(frames.size() == 1);
    CHECK(frames[0].size() == line.size());
    CHECK(framer.bytes_scanned() <= 2 * total);
}
