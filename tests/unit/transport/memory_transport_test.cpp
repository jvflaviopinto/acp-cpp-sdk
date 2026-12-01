#include "acp/transport/memory_transport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

using acp::core::ErrorKind;
using acp::transport::MemorySide;
using acp::transport::MemoryTransport;

namespace {

struct Recorder final : acp::transport::TransportEvents {
    std::string bytes;
    std::size_t chunks = 0;
    bool eof = false;
    std::vector<acp::core::Error> errors;
    std::function<void()> on_chunk;

    void on_bytes(std::span<const std::byte> chunk) override {
        bytes.append(reinterpret_cast<const char*>(chunk.data()), chunk.size());
        ++chunks;
        if (on_chunk) {
            on_chunk();
        }
    }
    void on_eof() override { eof = true; }
    void on_error(acp::core::Error error) override { errors.push_back(std::move(error)); }
};

} // namespace

TEST_CASE("memory transport delivers only on pump", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder a;
    Recorder b;
    pair.first->start(a);
    pair.second->start(b);

    REQUIRE(pair.first->write("hello\n").has_value());
    CHECK(pair.first->queued_bytes() == 6);
    CHECK(b.bytes.empty());

    CHECK(pair.link->pump() > 0);
    CHECK(b.bytes == "hello\n");
    CHECK(pair.first->queued_bytes() == 0);
    CHECK(pair.link->bytes_written(MemorySide::first) == 6);
    CHECK(pair.link->pump() == 0);
}

TEST_CASE("memory transport splits deliveries by chunk size", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder a;
    Recorder b;
    pair.first->start(a);
    pair.second->start(b);
    pair.link->set_chunk_size(1);
    REQUIRE(pair.second->write("abc").has_value());
    pair.link->pump();
    CHECK(a.bytes == "abc");
    CHECK(a.chunks == 3);
}

TEST_CASE("memory transport keeps bytes until the receiver starts", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder a;
    Recorder b;
    pair.first->start(a);
    REQUIRE(pair.first->write("x").has_value());
    CHECK(pair.link->pump() == 0);
    pair.second->start(b);
    pair.link->pump();
    CHECK(b.bytes == "x");
}

TEST_CASE("closing delivers pending bytes then EOF to the other side", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder a;
    Recorder b;
    pair.first->start(a);
    pair.second->start(b);
    REQUIRE(pair.first->write("last\n").has_value());
    pair.first->close();
    pair.first->close(); // idempotente

    auto after_close = pair.first->write("more");
    REQUIRE_FALSE(after_close.has_value());
    CHECK(after_close.error().kind == ErrorKind::closed);

    pair.link->pump();
    CHECK(b.bytes == "last\n");
    CHECK(b.eof);
    CHECK_FALSE(a.eof); // sem eventos para quem fechou
    CHECK(pair.link->is_closed(MemorySide::first));
}

TEST_CASE("destroying a transport closes it", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder b;
    pair.second->start(b);
    {
        Recorder a;
        pair.first->start(a);
        pair.first.reset();
    }
    pair.link->pump();
    CHECK(b.eof);
}

TEST_CASE("write errors and injected errors are reported", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder a;
    Recorder b;
    pair.first->start(a);
    pair.second->start(b);

    pair.link->set_write_error(MemorySide::first,
                               acp::core::Error{.kind = ErrorKind::transport, .message = "broken"});
    auto failed = pair.first->write("x");
    REQUIRE_FALSE(failed.has_value());
    CHECK(failed.error().kind == ErrorKind::transport);
    pair.link->set_write_error(MemorySide::first, std::nullopt);
    CHECK(pair.first->write("x").has_value());

    pair.link->inject_error(MemorySide::second,
                            acp::core::Error{.kind = ErrorKind::transport, .message = "read"});
    pair.link->pump();
    REQUIRE(b.errors.size() == 1);
    CHECK(b.errors[0].message == "read");
}

TEST_CASE("writes made while receiving are delivered in the same pump", "[transport][memory]") {
    auto pair = MemoryTransport::make_pair();
    Recorder a;
    Recorder b;
    pair.first->start(a);
    pair.second->start(b);
    b.on_chunk = [&] {
        if (b.chunks == 1) {
            REQUIRE(pair.second->write("pong").has_value());
        }
    };
    REQUIRE(pair.first->write("ping").has_value());
    pair.link->pump();
    CHECK(a.bytes == "pong");
}
