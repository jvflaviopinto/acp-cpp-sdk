#pragma once

#include <cstdint>
#include <memory>

namespace acp::rpc {

namespace detail {
class PeerState;
} // namespace detail

/// Handle de uma chamada em andamento. Move-only; destruir não cancela.
///
/// Deve ser usado no contexto serializado da conexão (REQ-LIFE-1). Depois que a chamada
/// conclui, os métodos não têm efeito.
class CallHandle {
public:
    /// Handle sem chamada associada.
    CallHandle() = default;
    CallHandle(std::weak_ptr<detail::PeerState> state, std::int64_t id) noexcept;
    CallHandle(const CallHandle&) = delete;
    CallHandle& operator=(const CallHandle&) = delete;
    CallHandle(CallHandle&&) noexcept = default;
    CallHandle& operator=(CallHandle&&) noexcept = default;
    ~CallHandle() = default;

    /// Envia `$/cancel_request`. A chamada continua pendente e conclui pela resposta do peer;
    /// erro `-32800` conclui com `ErrorKind::cancelled` (REQ-RPC-8). Idempotente.
    void cancel();

    /// Conclui a chamada já, pelo executor, com `ErrorKind::cancelled`. A resposta que chegar
    /// depois é descartada.
    void abandon();

    /// Verdadeiro se a chamada ainda está pendente.
    [[nodiscard]] bool pending() const noexcept;

    /// ID JSON-RPC da chamada, ou 0 se não houver.
    [[nodiscard]] std::int64_t id() const noexcept { return id_; }

private:
    std::weak_ptr<detail::PeerState> state_;
    std::int64_t id_ = 0;
};

} // namespace acp::rpc
