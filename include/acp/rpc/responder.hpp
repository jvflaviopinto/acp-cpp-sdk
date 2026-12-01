#pragma once

#include "acp/core/callback.hpp"
#include "acp/core/raw_json.hpp"
#include "acp/rpc/codec.hpp"
#include "acp/rpc/request_id.hpp"

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>

namespace acp::rpc {

/// Erro JSON-RPC enviado em resposta a uma requisição.
struct RpcError {
    std::int64_t code = 0;
    std::string message;
    std::optional<core::RawJson> data;
};

namespace detail {

class PeerState;

/// Núcleo não tipado de `Responder<R>`; definido em `.cpp`.
class ResponderCore {
public:
    ResponderCore() = default;
    ResponderCore(std::weak_ptr<PeerState> state, RequestId id, std::uint64_t generation) noexcept;
    ResponderCore(const ResponderCore&) = delete;
    ResponderCore& operator=(const ResponderCore&) = delete;
    ResponderCore(ResponderCore&& other) noexcept;
    ResponderCore& operator=(ResponderCore&& other) noexcept;
    /// Abandono: responde `-32603` se a conexão estiver aberta (REQ-RPC-6).
    ~ResponderCore();

    void resolve(core::Callback<void(JsonValue&)> encode);
    void reject(RpcError error);
    [[nodiscard]] bool cancel_requested() const noexcept;
    void on_cancel(core::Callback<void()> fn);
    [[nodiscard]] bool completed() const noexcept { return completed_; }
    [[nodiscard]] const std::optional<RequestId>& id() const noexcept { return id_; }
    /// Conclui sem escrever nada e tira a requisição da tabela de em andamento.
    void dismiss() noexcept;
    /// Marca como concluído sem responder nem mexer na tabela; o peer responde por conta própria.
    void release() noexcept { completed_ = true; }

private:
    void abandon() noexcept;

    std::weak_ptr<PeerState> state_;
    std::optional<RequestId> id_;
    std::uint64_t generation_ = 0;
    bool completed_ = true;
};

} // namespace detail

/// Token de conclusão de uma requisição recebida (REQ-RPC-6, padrão P6). Move-only.
///
/// Só a primeira conclusão tem efeito. Abandonado com a conexão aberta, responde `-32603`; com
/// a conexão fechada, não escreve. Deve ser usado no contexto serializado da conexão.
template <class R>
class Responder {
public:
    Responder() = default;
    explicit Responder(detail::ResponderCore core) noexcept : core_(std::move(core)) {}

    /// Responde com `result`.
    void resolve(const R& result) {
        core_.resolve([&result](JsonValue& encoded) { Codec<R>::encode(result, encoded); });
    }

    /// Responde com erro.
    void reject(RpcError error) { core_.reject(std::move(error)); }

    /// Verdadeiro se o peer enviou `$/cancel_request` para esta requisição (REQ-RPC-9).
    [[nodiscard]] bool cancel_requested() const noexcept { return core_.cancel_requested(); }

    /// Registra `fn` para quando o cancelamento for pedido. Se já foi, `fn` roda pelo executor.
    void on_cancel(core::Callback<void()> fn) { core_.on_cancel(std::move(fn)); }

    /// Verdadeiro depois da primeira conclusão.
    [[nodiscard]] bool completed() const noexcept { return core_.completed(); }

    /// ID da requisição, ou vazio num `Responder` vazio. Serve para ligar um cancelamento de
    /// outro protocolo, como o `notifications/cancelled` do MCP, à requisição em andamento.
    [[nodiscard]] const std::optional<RequestId>& id() const noexcept { return core_.id(); }

    /// Conclui sem enviar resposta: a requisição sai da tabela de em andamento, o ID fica livre
    /// e o abandono deixa de responder `-32603`. Só tem efeito antes da primeira conclusão.
    ///
    /// O JSON-RPC 2.0 espera uma resposta para toda requisição; use só quando o protocolo por
    /// cima proíbe responder, como o MCP depois de `notifications/cancelled`.
    void dismiss() noexcept { core_.dismiss(); }

private:
    detail::ResponderCore core_;
};

} // namespace acp::rpc
