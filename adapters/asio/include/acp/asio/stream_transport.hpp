#pragma once

#include "acp/asio/config.hpp"
#include "acp/core/result.hpp"
#include "acp/transport/transport.hpp"

#include <array>
#include <cstddef>
#include <deque>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <utility>

namespace acp::asio {

/// Transporte sobre streams Asio já abertos (REQ-ASIO-4): um socket, ou um par de descritores
/// ou handles. Mantém fila de escrita própria, com `queued_bytes()` exato.
///
/// Os eventos chegam pelo `strand` da conexão, nunca de dentro de `start`, `write` ou `close`.
/// As operações pendentes seguram o estado interno; destruir o transporte cancela-as.
template <class ReadStream, class WriteStream = ReadStream>
class BasicStreamTransport final : public transport::Transport {
public:
    /// Lê de `read` e escreve em `write`.
    BasicStreamTransport(Strand strand, ReadStream read, WriteStream write)
        : impl_(std::make_shared<Impl>(std::move(strand), std::move(read), std::move(write))) {}

    /// Um só stream bidirecional, como um socket.
    BasicStreamTransport(Strand strand, ReadStream stream)
        requires std::is_same_v<ReadStream, WriteStream>
        : impl_(std::make_shared<Impl>(std::move(strand), std::move(stream))) {}

    BasicStreamTransport(const BasicStreamTransport&) = delete;
    BasicStreamTransport(BasicStreamTransport&&) = delete;
    BasicStreamTransport& operator=(const BasicStreamTransport&) = delete;
    BasicStreamTransport& operator=(BasicStreamTransport&&) = delete;
    ~BasicStreamTransport() override { close(); }

    void start(transport::TransportEvents& events) override {
        if (impl_->closed || impl_->events != nullptr) {
            return;
        }
        impl_->events = &events;
        net::post(impl_->strand, [impl = impl_] { Impl::read(impl); });
    }

    [[nodiscard]] core::Result<void> write(std::string frame) override {
        if (impl_->closed) {
            return core::make_error(core::ErrorKind::closed, "transporte fechado");
        }
        impl_->queued += frame.size();
        impl_->queue.push_back(std::move(frame));
        if (!impl_->writing) {
            Impl::write(impl_);
        }
        return {};
    }

    [[nodiscard]] std::size_t queued_bytes() const noexcept override { return impl_->queued; }

    void close() noexcept override {
        if (impl_->closed) {
            return;
        }
        impl_->closed = true;
        impl_->events = nullptr;
        impl_->queue.clear();
        impl_->queued = 0;
        error_code ignored;
        impl_->reader().close(ignored);
        if (!impl_->single) {
            impl_->writer().close(ignored);
        }
    }

private:
    struct Impl {
        Impl(Strand s, ReadStream r, WriteStream w)
            : strand(std::move(s)), read_stream(std::move(r)), write_stream(std::move(w)) {}
        Impl(Strand s, ReadStream stream)
            : strand(std::move(s)), read_stream(std::move(stream)), single(true) {}

        ReadStream& reader() { return read_stream; }
        WriteStream& writer() {
            if constexpr (std::is_same_v<ReadStream, WriteStream>) {
                return single ? read_stream : *write_stream;
            } else {
                return *write_stream;
            }
        }

        static void read(const std::shared_ptr<Impl>& self) {
            if (self->closed) {
                return;
            }
            self->reader().async_read_some(
                net::buffer(self->buffer),
                net::bind_executor(self->strand, [self](const error_code& ec, std::size_t n) {
                    if (self->closed || self->events == nullptr) {
                        return;
                    }
                    if (!ec) {
                        self->events->on_bytes(std::as_bytes(std::span{self->buffer.data(), n}));
                        read(self);
                        return;
                    }
                    if (ec == net::error::eof) {
                        self->events->on_eof();
                        return;
                    }
                    self->events->on_error(
                        core::Error{.kind = core::ErrorKind::transport,
                                    .message = "falha de leitura: " + ec.message(),
                                    .code = std::nullopt,
                                    .data = std::nullopt});
                }));
        }

        static void write(const std::shared_ptr<Impl>& self) {
            if (self->closed || self->queue.empty()) {
                self->writing = false;
                return;
            }
            self->writing = true;
            // O frame em voo sai da fila e fica com o handler: close() limpa a fila enquanto a
            // escrita ainda lê o buffer.
            auto frame = std::make_shared<std::string>(std::move(self->queue.front()));
            self->queue.pop_front();
            net::async_write(self->writer(), net::buffer(*frame),
                             net::bind_executor(
                                 self->strand, [self, frame](const error_code& ec, std::size_t n) {
                                     if (self->closed) {
                                         return;
                                     }
                                     if (ec) {
                                         self->writing = false;
                                         if (self->events != nullptr) {
                                             self->events->on_error(core::Error{
                                                 .kind = core::ErrorKind::transport,
                                                 .message = "falha de escrita: " + ec.message(),
                                                 .code = std::nullopt,
                                                 .data = std::nullopt});
                                         }
                                         return;
                                     }
                                     self->queued -= n;
                                     write(self);
                                 }));
        }

        Strand strand;
        ReadStream read_stream;
        std::optional<WriteStream> write_stream;
        bool single = false;
        transport::TransportEvents* events = nullptr;
        bool closed = false;
        bool writing = false;
        std::deque<std::string> queue;
        std::size_t queued = 0;
        std::array<char, 65536> buffer{};
    };

    std::shared_ptr<Impl> impl_;
};

#if defined(_WIN32)
/// Par de handles abertos com E/S sobreposta (por exemplo, pipes nomeados).
using StreamTransport = BasicStreamTransport<net::windows::stream_handle>;
#else
/// Par de descritores, como stdin/stdout ou as pontas de um pipe.
using StreamTransport = BasicStreamTransport<net::posix::stream_descriptor>;
#endif

} // namespace acp::asio
