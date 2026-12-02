// REQ-TRN-9 e REQ-LIFE-6: StdioTransport sobrevive à destruição do Peer dentro de um handler e
// não trata EINTR como falha de leitura.

#include "acp/transport/stdio_transport.hpp"

#include "acp/rpc/peer.hpp"

#include "support/peer_fixture.hpp"
#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#if !defined(_WIN32)
#include <pthread.h>
#include <unistd.h>

#include <chrono>
#include <csignal>
#include <thread>
#endif

namespace {

struct FileCloser {
    void operator()(std::FILE* file) const noexcept {
        std::fclose(file); // NOLINT(cppcoreguidelines-owning-memory)
    }
};
using File = std::unique_ptr<std::FILE, FileCloser>;

/// Arquivo temporário apagado ao fechar.
File temporary_file() {
#if defined(_MSC_VER)
    std::FILE* file = nullptr;
    return File{tmpfile_s(&file) == 0 ? file : nullptr};
#else
    return File{std::tmpfile()}; // NOLINT(cppcoreguidelines-owning-memory)
#endif
}

/// Arquivo temporário com `text`, já rebobinado para leitura.
File input_with(const std::string& text) {
    File file = temporary_file();
    REQUIRE(file != nullptr);
    REQUIRE(std::fwrite(text.data(), 1, text.size(), file.get()) == text.size());
    REQUIRE(std::fseek(file.get(), 0, SEEK_SET) == 0);
    return file;
}

} // namespace

TEST_CASE("stdio run_blocking survives the Peer destroyed inside a handler", "[transport][stdio]") {
    const File in = input_with(R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"bye"}})"
                               "\n"
                               R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"late"}})"
                               "\n");
    const File out = temporary_file();
    REQUIRE(out != nullptr);
    auto transport = std::make_unique<acp::transport::StdioTransport>(in.get(), out.get());
    auto& stdio = *transport;
    std::optional<acp::rpc::Peer> peer;
    peer.emplace(std::move(transport), acp::rpc::PeerOptions{.executor = stdio.executor()});
    int notes = 0;
    peer->on_notification(acp::test::note_method, [&](acp::test::Text /*params*/) {
        ++notes;
        peer.reset(); // destrói o Peer e, com ele, o transporte (REQ-LIFE-6)
    });
    peer->start();
    CHECK(stdio.run_blocking().has_value());
    CHECK(notes == 1);
}

#if !defined(_WIN32)
namespace {
void ignore_signal(int /*signal*/) {}
} // namespace

TEST_CASE("stdio run_blocking retries a read interrupted by a signal", "[transport][stdio]") {
    struct sigaction action {};
    action.sa_handler = ignore_signal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0; // sem SA_RESTART: read() volta com EINTR
    struct sigaction previous {};
    REQUIRE(sigaction(SIGUSR1, &action, &previous) == 0);

    std::array<int, 2> fds{-1, -1};
    REQUIRE(::pipe(fds.data()) == 0);
    const File in{::fdopen(fds[0], "rb")}; // NOLINT(cppcoreguidelines-owning-memory)
    REQUIRE(in != nullptr);
    const File out = temporary_file();
    REQUIRE(out != nullptr);
    auto transport = std::make_unique<acp::transport::StdioTransport>(in.get(), out.get());
    auto& stdio = *transport;
    acp::rpc::Peer peer{std::move(transport), acp::rpc::PeerOptions{.executor = stdio.executor()}};
    std::string seen;
    peer.on_notification(acp::test::note_method,
                         [&](acp::test::Text params) { seen = params.text; });
    peer.start();

    const pthread_t reader = ::pthread_self();
    std::thread writer{[reader, fd = fds[1]] {
        std::this_thread::sleep_for(std::chrono::milliseconds{200});
        ::pthread_kill(reader, SIGUSR1);
        std::this_thread::sleep_for(std::chrono::milliseconds{200});
        const std::string line =
            R"({"jsonrpc":"2.0","method":"test/note","params":{"text":"after"}})"
            "\n";
        (void)::write(fd, line.data(), line.size());
        ::close(fd);
    }};
    const auto result = stdio.run_blocking();
    writer.join();
    CHECK(result.has_value());
    CHECK(seen == "after");
    sigaction(SIGUSR1, &previous, nullptr);
}
#endif
