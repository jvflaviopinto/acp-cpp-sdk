#include <acp/asio/config.hpp>
#include <acp/asio/operations.hpp>
#include <acp/asio/stream_transport.hpp>

int main() {
    acp::asio::net::io_context io;
    auto executor = acp::asio::make_executor(acp::asio::net::make_strand(io));
    int ran = 0;
    executor([&ran] { ++ran; });
    io.run();
    return ran == 1 ? 0 : 1;
}
