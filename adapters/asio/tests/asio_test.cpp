// AT-19: cliente e echo_agent sobre sockets TCP de loopback, com use_awaitable, use_future,
// callbacks e cancelamento pelo slot do Asio (REQ-ASIO-1 a 6).

#include "acp/asio/config.hpp"
#include "acp/asio/operations.hpp"
#include "acp/asio/stream_transport.hpp"
#include "acp/content.hpp"

#include "echo_agent/echo_agent.hpp"
#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <cstddef>
#include <future>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <variant>
#include <vector>

namespace net = acp::asio::net;
namespace schema = acp::schema;
using acp::core::Result;
using tcp = net::ip::tcp;
using SocketTransport = acp::asio::BasicStreamTransport<tcp::socket>;

namespace {

struct Fixture {
    Fixture() : client_strand(net::make_strand(io)), agent_strand(net::make_strand(io)) {
        tcp::acceptor acceptor{io, tcp::endpoint{net::ip::address_v4::loopback(), 0}};
        tcp::socket client_socket{io};
        client_socket.connect(acceptor.local_endpoint());
        tcp::socket agent_socket = acceptor.accept();

        agent.emplace(acp::examples::make_echo_agent(
            std::make_unique<SocketTransport>(agent_strand, std::move(agent_socket)),
            acp::asio::make_executor(agent_strand)));
        net::post(agent_strand, [this] { agent->start(); });

        acp::client::Options options;
        options.executor = acp::asio::make_executor(client_strand);
        connector.emplace(
            std::make_unique<SocketTransport>(client_strand, std::move(client_socket)),
            acp::client::Handlers{}, std::move(options));
    }

    net::io_context io;
    acp::asio::Strand client_strand;
    acp::asio::Strand agent_strand;
    std::optional<acp::agent::Connector> agent;
    std::optional<acp::client::Connector> connector;
};

net::awaitable<void> full_flow(Fixture& f, std::optional<schema::StopReason>& stop,
                               std::string& reply) {
    // Argumentos em variáveis locais: temporários com chaves dentro de co_await geram um ICE no
    // GCC 13.
    schema::Implementation info{};
    info.name = "asio";
    info.version = "1";
    auto connection = co_await acp::asio::async_initialize(f.client_strand, *f.connector,
                                                           std::move(info), net::use_awaitable);
    REQUIRE(connection.has_value());
    schema::NewSessionRequest request{};
    request.cwd = "/";
    auto session = co_await acp::asio::async_new_session(f.client_strand, *connection, request,
                                                         net::use_awaitable);
    REQUIRE(session.has_value());
    std::vector<schema::ContentBlock> content;
    content.push_back(acp::text("hello asio"));
    auto response = co_await acp::asio::async_prompt(f.client_strand, *session, std::move(content),
                                                     net::use_awaitable);
    REQUIRE(response.has_value());
    stop = response->stop_reason;
    for (const auto& entry : session->state().timeline) {
        if (const auto* message = std::get_if<acp::client::MessageEntry>(&entry.item)) {
            reply += std::get<schema::TextContent>(message->content.at(0)).text;
        }
    }
    connection->close();
}

} // namespace

TEST_CASE("asio: full flow with use_awaitable", "[asio]") {
    Fixture f;
    std::optional<schema::StopReason> stop;
    std::string reply;
    net::co_spawn(f.io, full_flow(f, stop, reply), [](const std::exception_ptr& error) {
        if (error) {
            std::rethrow_exception(error);
        }
    });
    f.io.run_for(std::chrono::seconds{10});
    CHECK(stop == schema::StopReason::end_turn);
    CHECK(reply == "hello asio");
}

TEST_CASE("asio: use_future and callbacks", "[asio]") {
    Fixture f;
    auto connection_future = acp::asio::async_initialize(
        f.client_strand, *f.connector, schema::Implementation{.name = "asio", .version = "1"},
        net::use_future);
    while (connection_future.wait_for(std::chrono::seconds{0}) != std::future_status::ready) {
        if (f.io.run_one_for(std::chrono::seconds{5}) == 0) {
            break;
        }
    }
    auto connection = connection_future.get();
    REQUIRE(connection.has_value());

    std::optional<Result<acp::client::Session>> session;
    schema::NewSessionRequest request{};
    request.cwd = "/";
    acp::asio::async_new_session(
        f.client_strand, *connection, request,
        [&](Result<acp::client::Session> result) { session = std::move(result); });
    while (!session && f.io.run_one_for(std::chrono::seconds{5}) != 0) {
    }
    REQUIRE(session.has_value());
    CHECK((*session)->id().value() == "session-1");
    connection->close();
    f.io.run_for(std::chrono::milliseconds{200});
}

TEST_CASE("asio: cancellation slot cancels the prompt turn", "[asio][cancel]") {
    Fixture f;
    std::optional<acp::client::Connection> connection;
    std::optional<acp::client::Session> session;
    acp::asio::async_initialize(
        f.client_strand, *f.connector, schema::Implementation{.name = "asio", .version = "1"},
        [&](Result<acp::client::Connection> r) { connection.emplace(std::move(*r)); });
    while (!connection && f.io.run_one_for(std::chrono::seconds{5}) != 0) {
    }
    REQUIRE(connection.has_value());
    schema::NewSessionRequest request{};
    request.cwd = "/";
    acp::asio::async_new_session(
        f.client_strand, *connection, request,
        [&](Result<acp::client::Session> r) { session.emplace(std::move(*r)); });
    while (!session && f.io.run_one_for(std::chrono::seconds{5}) != 0) {
    }
    REQUIRE(session.has_value());

    net::cancellation_signal signal;
    std::optional<schema::StopReason> stop;
    acp::asio::async_prompt(
        f.client_strand, *session, {acp::text("/wait")},
        net::bind_cancellation_slot(signal.slot(), [&](Result<schema::PromptResponse> r) {
            REQUIRE(r.has_value());
            stop = r->stop_reason;
        }));
    f.io.run_for(std::chrono::milliseconds{300});
    CHECK_FALSE(stop.has_value());
    signal.emit(net::cancellation_type::terminal);
    while (!stop && f.io.run_one_for(std::chrono::seconds{5}) != 0) {
    }
    CHECK(stop == schema::StopReason::cancelled);
    connection->close();
    f.io.run_for(std::chrono::milliseconds{200});
}

TEST_CASE("asio: stream transport reports exact queued bytes", "[asio][transport]") {
    net::io_context io;
    auto strand = net::make_strand(io);
    tcp::acceptor acceptor{io, tcp::endpoint{net::ip::address_v4::loopback(), 0}};
    tcp::socket a{io};
    a.connect(acceptor.local_endpoint());
    tcp::socket b = acceptor.accept();
    SocketTransport transport{strand, std::move(a)};
    REQUIRE(transport.write("hello\n").has_value());
    REQUIRE(transport.write("world\n").has_value());
    CHECK(transport.queued_bytes() == 12);
    io.run_for(std::chrono::milliseconds{200});
    CHECK(transport.queued_bytes() == 0);
    transport.close();
    CHECK(transport.write("x").error().kind == acp::core::ErrorKind::closed);
}

namespace {

/// Stream de escrita controlado pelo teste: guarda a operação pendente e só a conclui quando o
/// teste manda, lendo o buffer nesse momento, como o kernel faz numa escrita sobreposta.
struct PendingWrites {
    net::const_buffer buffer;
    net::any_completion_handler<void(acp::asio::error_code, std::size_t)> handler;
    std::string written;
    bool closed = false;

    void complete(const net::any_io_executor& executor) {
        REQUIRE(handler);
        const auto* bytes = static_cast<const char*>(buffer.data());
        written.append(bytes, buffer.size());
        net::post(executor, [h = std::move(handler), n = buffer.size()]() mutable {
            std::move(h)(acp::asio::error_code{}, n);
        });
    }
};

class ManualStream {
public:
    using executor_type = net::any_io_executor;

    ManualStream(executor_type executor, std::shared_ptr<PendingWrites> log)
        : executor_(std::move(executor)), log_(std::move(log)) {}

    executor_type get_executor() const { return executor_; }

    template <class Buffers, class Token>
    auto async_write_some(const Buffers& buffers, Token&& token) {
        return net::async_initiate<Token, void(acp::asio::error_code, std::size_t)>(
            [log = log_](auto handler, const Buffers& b) {
                log->buffer = *net::buffer_sequence_begin(b);
                log->handler = std::move(handler);
            },
            token, buffers);
    }

    template <class Buffers, class Token>
    auto async_read_some(const Buffers& /*buffers*/, Token&& token) {
        return net::async_initiate<Token, void(acp::asio::error_code, std::size_t)>(
            [](auto /*handler*/) {}, token);
    }

    void close(acp::asio::error_code& /*ec*/) { log_->closed = true; }

private:
    executor_type executor_;
    std::shared_ptr<PendingWrites> log_;
};

} // namespace

TEST_CASE("asio: stream transport keeps the in-flight frame alive across close",
          "[asio][transport]") {
    net::io_context io;
    auto strand = net::make_strand(io);
    auto log = std::make_shared<PendingWrites>();
    acp::asio::BasicStreamTransport<ManualStream> transport{strand,
                                                            ManualStream{io.get_executor(), log}};
    const std::string frame(4096, 'x'); // fora do SSO: o buffer vive no heap
    REQUIRE(transport.write(frame).has_value());
    REQUIRE(log->handler);
    transport.close(); // a escrita continua pendente, como no IOCP
    CHECK(log->closed);
    log->complete(io.get_executor());
    io.run_for(std::chrono::milliseconds{50});
    CHECK(log->written == frame);
}

TEST_CASE("asio: cancellation emitted before the operation starts is not lost", "[asio][cancel]") {
    Fixture f;
    std::optional<acp::client::Connection> connection;
    std::optional<acp::client::Session> session;
    acp::asio::async_initialize(
        f.client_strand, *f.connector, schema::Implementation{.name = "asio", .version = "1"},
        [&](Result<acp::client::Connection> r) { connection.emplace(std::move(*r)); });
    while (!connection && f.io.run_one_for(std::chrono::seconds{5}) != 0) {
    }
    REQUIRE(connection.has_value());
    schema::NewSessionRequest request{};
    request.cwd = "/";
    acp::asio::async_new_session(
        f.client_strand, *connection, request,
        [&](Result<acp::client::Session> r) { session.emplace(std::move(*r)); });
    while (!session && f.io.run_one_for(std::chrono::seconds{5}) != 0) {
    }
    REQUIRE(session.has_value());

    net::cancellation_signal signal;
    std::optional<schema::StopReason> stop;
    acp::asio::async_prompt(
        f.client_strand, *session, {acp::text("/wait")},
        net::bind_cancellation_slot(signal.slot(), [&](Result<schema::PromptResponse> r) {
            REQUIRE(r.has_value());
            stop = r->stop_reason;
        }));
    signal.emit(net::cancellation_type::terminal); // antes de a operação rodar no strand
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds{5};
    while (!stop && std::chrono::steady_clock::now() < deadline) {
        f.io.run_for(std::chrono::milliseconds{50});
    }
    CHECK(stop == schema::StopReason::cancelled);
    connection->close();
    f.io.run_for(std::chrono::milliseconds{200});
}

TEST_CASE("asio: the handler executor keeps work until the operation completes", "[asio]") {
    Fixture f;
    net::io_context handler_io;
    std::atomic<bool> completed{false};
    // O resultado só é movido na outra thread; o fechamento acontece aqui, depois do join.
    std::optional<Result<acp::client::Connection>> outcome;
    acp::asio::async_initialize(
        f.client_strand, *f.connector, schema::Implementation{.name = "asio", .version = "1"},
        net::bind_executor(handler_io, [&](Result<acp::client::Connection> r) {
            outcome.emplace(std::move(r));
            completed = true;
        }));
    // Sem trabalho pendente, run() voltaria já e a conclusão nunca rodaria.
    std::thread handler_thread{[&] { handler_io.run(); }};
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds{5};
    while (!completed && std::chrono::steady_clock::now() < deadline) {
        f.io.run_for(std::chrono::milliseconds{20});
    }
    if (!completed) {
        handler_io.stop();
    }
    handler_thread.join();
    REQUIRE(completed);
    REQUIRE(outcome.has_value());
    CHECK(outcome->has_value());
    net::post(f.client_strand, [&] { outcome.reset(); });
    f.io.run_for(std::chrono::milliseconds{200});
}

#if defined(ACP_ASIO_USE_BOOST) && defined(ACP_ECHO_AGENT)
#include "acp/asio/process_transport.hpp"

TEST_CASE("asio: process transport runs echo_agent with Boost.Process", "[asio][process]") {
    net::io_context io;
    auto strand = net::make_strand(io);
    acp::asio::ProcessOptions process;
    process.program = ACP_ECHO_AGENT;
    process.grace = std::chrono::milliseconds{300};
    acp::client::Options options;
    options.executor = acp::asio::make_executor(strand);
    acp::client::Connector connector{
        std::make_unique<acp::asio::ProcessTransport>(strand, std::move(process)),
        acp::client::Handlers{}, std::move(options)};
    std::optional<Result<acp::client::Connection>> connection;
    acp::asio::async_initialize(
        strand, connector, schema::Implementation{.name = "asio", .version = "1"},
        [&](Result<acp::client::Connection> r) { connection = std::move(r); });
    while (!connection && io.run_one_for(std::chrono::seconds{10}) != 0) {
    }
    REQUIRE(connection.has_value());
    REQUIRE(connection->has_value());
    CHECK((*connection)->agent_info()->name == "acp-cpp-echo-agent");
    (*connection)->close();
    io.run_for(std::chrono::seconds{1});
}
#endif
