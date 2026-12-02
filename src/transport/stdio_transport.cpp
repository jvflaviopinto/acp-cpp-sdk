// Único ponto de I/O de acp::rpc (ADR-0010): o restante do núcleo não faz syscalls.

#include "acp/transport/stdio_transport.hpp"

#include <array>
#include <span>
#include <utility>

#if defined(_WIN32)
#include <fcntl.h>
#include <io.h>
#else
#include <unistd.h>

#include <cerrno>
#endif

namespace acp::transport {

namespace {

void set_binary(std::FILE* file) {
#if defined(_WIN32)
    (void)_setmode(_fileno(file), _O_BINARY);
#else
    (void)file;
#endif
}

// Lê o que estiver disponível, sem esperar encher o buffer: fread bloquearia numa conversa por
// linhas até chegarem mais dados.
long long read_some(std::FILE* file, char* buffer, std::size_t size) {
#if defined(_WIN32)
    return _read(_fileno(file), buffer, static_cast<unsigned>(size));
#else
    for (;;) {
        const auto count = ::read(fileno(file), buffer, size);
        if (count >= 0 || errno != EINTR) {
            return count;
        }
        // Sinal no meio da leitura: não é falha, tenta de novo.
    }
#endif
}

} // namespace

StdioTransport::StdioTransport() : StdioTransport(stdin, stdout) {}

StdioTransport::StdioTransport(std::FILE* in, std::FILE* out) : in_(in), out_(out) {
    set_binary(in_);
    set_binary(out_);
}

StdioTransport::~StdioTransport() {
    close();
    queue_->destroyed = true;
}

void StdioTransport::start(TransportEvents& events) {
    if (!closed_) {
        events_ = &events;
    }
}

core::Result<void> StdioTransport::write(std::string frame) {
    if (closed_) {
        return core::make_error(core::ErrorKind::closed, "transporte fechado");
    }
    if (std::fwrite(frame.data(), 1, frame.size(), out_) != frame.size()
        || std::fflush(out_) != 0) {
        return core::make_error(core::ErrorKind::transport, "falha ao escrever na saída");
    }
    return {};
}

void StdioTransport::close() noexcept {
    closed_ = true;
    events_ = nullptr;
}

core::Executor StdioTransport::executor() {
    return
        [queue = queue_](core::Callback<void()> task) { queue->tasks.push_back(std::move(task)); };
}

void StdioTransport::drain() {
    // Segura a fila: uma tarefa pode destruir o Peer e, com ele, este transporte.
    const auto queue = queue_;
    while (!queue->tasks.empty()) {
        auto task = std::move(queue->tasks.front());
        queue->tasks.pop_front();
        task();
    }
}

core::Result<void> StdioTransport::run_blocking() {
    if (events_ == nullptr && !closed_) {
        return core::make_error(core::ErrorKind::invalid_state, "run_blocking antes de start");
    }
    // Depois de cada drain(), `this` pode ter sido destruído por uma tarefa: só a fila local,
    // compartilhada, diz se ainda é seguro tocar nos membros.
    const auto queue = queue_;
    std::array<char, 65536> buffer{};
    bool eof = false;
    for (;;) {
        drain();
        if (queue->destroyed) {
            return {};
        }
        if (closed_ || eof) {
            // Depois do EOF, o Peer fecha o transporte numa tarefa; as tarefas restantes rodam.
            drain();
            return {};
        }
        const auto count = read_some(in_, buffer.data(), buffer.size());
        if (closed_ || events_ == nullptr) {
            continue;
        }
        if (count > 0) {
            events_->on_bytes(
                std::as_bytes(std::span{buffer.data(), static_cast<std::size_t>(count)}));
        } else if (count == 0) {
            eof = true;
            events_->on_eof();
        } else {
            events_->on_error(core::Error{.kind = core::ErrorKind::transport,
                                          .message = "falha ao ler a entrada",
                                          .code = std::nullopt,
                                          .data = std::nullopt});
            drain();
            return core::make_error(core::ErrorKind::transport, "falha ao ler a entrada");
        }
    }
}

} // namespace acp::transport
