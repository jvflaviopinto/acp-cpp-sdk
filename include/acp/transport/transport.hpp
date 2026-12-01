#pragma once

#include "acp/core/result.hpp"

#include <cstddef>
#include <span>
#include <string>

namespace acp::transport {

/// Receptor dos eventos de um `Transport`; implementado pelo `Peer` (seção 5.2).
///
/// Os eventos ocorrem no contexto serializado da conexão, nunca de dentro de `start`, `write`
/// ou `close`, e nenhum ocorre depois de `close()` (REQ-TRN-2).
class TransportEvents {
public:
    /// Bytes recebidos, em ordem e sem interpretação. `chunk` só vale durante a chamada.
    virtual void on_bytes(std::span<const std::byte> chunk) = 0;
    /// O outro lado fechou o fluxo. É o último evento.
    virtual void on_eof() = 0;
    /// Falha de leitura ou escrita. Normalmente seguida de fechamento.
    virtual void on_error(core::Error error) = 0;

protected:
    TransportEvents() = default;
    TransportEvents(const TransportEvents&) = default;
    TransportEvents(TransportEvents&&) = default;
    TransportEvents& operator=(const TransportEvents&) = default;
    TransportEvents& operator=(TransportEvents&&) = default;
    ~TransportEvents() = default;
};

/// Canal de bytes ordenado e bidirecional; implementado pelo host ou por um adaptador
/// (REQ-TRN-1).
class Transport {
public:
    Transport() = default;
    Transport(const Transport&) = delete;
    Transport(Transport&&) = delete;
    Transport& operator=(const Transport&) = delete;
    Transport& operator=(Transport&&) = delete;
    virtual ~Transport() = default;

    /// Começa a entregar eventos a `events`, que deve viver até `close()` ou até a destruição do
    /// transporte. Chamado uma vez.
    virtual void start(TransportEvents& events) = 0;

    /// Enfileira `frame` inteiro para envio, sem bloquear.
    ///
    /// Erros: `ErrorKind::closed` depois de `close()`; `ErrorKind::transport` em falha do meio.
    [[nodiscard]] virtual core::Result<void> write(std::string frame) = 0;

    /// Bytes aceitos por `write` e ainda não entregues ao meio.
    [[nodiscard]] virtual std::size_t queued_bytes() const noexcept = 0;

    /// Fecha o canal. Idempotente; depois dele, nenhum evento.
    virtual void close() noexcept = 0;
};

} // namespace acp::transport
