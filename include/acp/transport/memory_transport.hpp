#pragma once

#include "acp/core/result.hpp"
#include "acp/transport/transport.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>

namespace acp::transport {

class MemoryLink;

/// Um dos dois lados de um par em memória criado por `MemoryTransport::make_pair()`.
enum class MemorySide { first, second };

/// Transporte em memória para testes (REQ-TRN-10). Não cria threads: os bytes só chegam ao
/// outro lado quando o teste chama `MemoryLink::pump()`.
class MemoryTransport final : public Transport {
public:
    /// Os dois lados conectados e o controle do enlace.
    struct Pair {
        std::unique_ptr<MemoryTransport> first;
        std::unique_ptr<MemoryTransport> second;
        std::shared_ptr<MemoryLink> link;
    };

    /// Cria dois transportes ligados entre si.
    [[nodiscard]] static Pair make_pair();

    MemoryTransport(std::shared_ptr<MemoryLink> link, MemorySide side) noexcept;
    MemoryTransport(const MemoryTransport&) = delete;
    MemoryTransport(MemoryTransport&&) = delete;
    MemoryTransport& operator=(const MemoryTransport&) = delete;
    MemoryTransport& operator=(MemoryTransport&&) = delete;
    /// Equivale a `close()`.
    ~MemoryTransport() override;

    void start(TransportEvents& events) override;
    [[nodiscard]] core::Result<void> write(std::string frame) override;
    [[nodiscard]] std::size_t queued_bytes() const noexcept override;
    void close() noexcept override;

private:
    std::shared_ptr<MemoryLink> link_;
    MemorySide side_;
};

/// Controle de um par em memória, compartilhado pelos dois transportes e pelo teste.
class MemoryLink {
public:
    MemoryLink() = default;

    /// Entrega bytes pendentes, EOF e erros injetados até não haver mais o que entregar.
    /// Escritas feitas durante a entrega também são entregues. Devolve o número de eventos.
    std::size_t pump();

    /// Divide as entregas em pedaços de até `bytes` (0 entrega tudo de uma vez). Serve para
    /// testar mensagens divididas em várias leituras.
    void set_chunk_size(std::size_t bytes) noexcept { chunk_size_ = bytes; }

    /// Faz `write` do lado `side` falhar com `error` até ser chamado com vazio.
    void set_write_error(MemorySide side, std::optional<core::Error> error);

    /// Entrega `error` ao lado `side` no próximo `pump()`.
    void inject_error(MemorySide side, core::Error error);

    /// Bytes escritos pelo lado `side` desde a criação.
    [[nodiscard]] std::size_t bytes_written(MemorySide side) const noexcept;

    /// Verdadeiro se o lado `side` chamou `close()` ou foi destruído.
    [[nodiscard]] bool is_closed(MemorySide side) const noexcept;

private:
    friend class MemoryTransport;

    struct End {
        TransportEvents* events = nullptr;
        bool closed = false;
        bool eof_delivered = false;
        std::string outbound;
        std::size_t written = 0;
        std::optional<core::Error> write_error;
        std::optional<core::Error> injected_error;
    };

    End& end(MemorySide side) noexcept { return side == MemorySide::first ? first_ : second_; }
    [[nodiscard]] const End& end(MemorySide side) const noexcept {
        return side == MemorySide::first ? first_ : second_;
    }
    std::size_t deliver(MemorySide from);

    End first_;
    End second_;
    std::size_t chunk_size_ = 0;
};

} // namespace acp::transport
