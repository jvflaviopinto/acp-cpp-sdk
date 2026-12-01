#pragma once

#include "acp/core/callback.hpp"
#include "acp/core/limits.hpp"
#include "acp/core/raw_json.hpp"
#include "acp/core/result.hpp"
#include "acp/rpc/call_handle.hpp"
#include "acp/rpc/codec.hpp"
#include "acp/rpc/method.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/rpc/tracer.hpp"
#include "acp/transport/transport.hpp"

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace acp::rpc {

/// O que fazer com uma linha recebida que não é JSON (REQ-TRN-8). As duas políticas contam para
/// `Limits::max_stray_lines`.
enum class StrayLinePolicy {
    reply_parse_error, ///< Responde `-32700` com `id` nulo e continua. Padrão do agente.
    ignore             ///< Só reporta ao `Tracer` e continua. Padrão do cliente.
};

/// Configuração de um `Peer`.
struct PeerOptions {
    /// Contexto serializado da conexão. Obrigatório.
    core::Executor executor;
    core::Limits limits;
    StrayLinePolicy stray_line_policy = StrayLinePolicy::reply_parse_error;
    /// Observador opcional.
    Tracer tracer;
    /// Inclui a mensagem inteira em `TraceEvent::content`.
    bool trace_content = false;
};

namespace detail {

class PeerState;

using EncodeFn = core::Callback<void(JsonValue&)>;
using ResultFn = core::Callback<void(core::Result<const JsonValue*>, DecodeContext&)>;
// O handler recebe o ResponderCore por referência e só o move quando os parâmetros decodificam;
// assim uma falha de decodificação não dispara a resposta de abandono.
using RequestFn =
    core::Callback<core::Result<void>(const JsonValue&, DecodeContext&, ResponderCore&)>;
using NotificationFn = core::Callback<core::Result<void>(const JsonValue&, DecodeContext&)>;

} // namespace detail

/// Conexão JSON-RPC 2.0 bidirecional sobre um `Transport` (seção 5.4). Não conhece ACP.
///
/// Todas as chamadas ocorrem no contexto serializado definido por `PeerOptions::executor`
/// (REQ-LIFE-1), e todo callback do usuário roda por ele, nunca dentro de uma chamada ao `Peer`
/// (REQ-LIFE-3). Destruir o `Peer` equivale a `close()`; callbacks podem destruí-lo.
class Peer {
public:
    Peer(std::unique_ptr<transport::Transport> transport, PeerOptions options);
    Peer(const Peer&) = delete;
    Peer& operator=(const Peer&) = delete;
    Peer(Peer&&) noexcept = default;
    Peer& operator=(Peer&& other) noexcept;
    ~Peer();

    /// Inicia o transporte. Registre os handlers antes.
    void start();

    /// Envia uma requisição. `done` roda exatamente uma vez, pelo executor, com o resultado, o
    /// erro remoto ou a falha local (REQ-RPC-4, REQ-LIFE-4). `params` é copiado antes do retorno.
    template <class P, class R>
    CallHandle call(Method<P, R> method, const std::type_identity_t<P>& params,
                    std::type_identity_t<core::Callback<void(core::Result<R>)>> done) {
        return call_erased(
            method.name, [&params](JsonValue& encoded) { Codec<P>::encode(params, encoded); },
            [done = std::move(done)](core::Result<const JsonValue*> result,
                                     DecodeContext& context) mutable {
                if (!result) {
                    done(std::unexpected(std::move(result.error())));
                    return;
                }
                done(Codec<R>::decode(**result, context));
            });
    }

    /// Envia uma notificação. Sucesso só indica que a mensagem entrou na fila (REQ-RPC-4).
    ///
    /// Erros: `invalid_state` antes de `start`; `closed`; `limit_exceeded` com a fila cheia;
    /// `transport`.
    template <class P>
    [[nodiscard]] core::Result<void> notify(Notification<P> notification,
                                            const std::type_identity_t<P>& params) {
        return notify_erased(notification.name,
                             [&params](JsonValue& encoded) { Codec<P>::encode(params, encoded); });
    }

    /// Registra o handler de `method`. Parâmetros que não decodificam recebem `-32602` sem
    /// chegar ao handler (REQ-RPC-5).
    template <class P, class R>
    void on_request(Method<P, R> method,
                    std::type_identity_t<core::Callback<void(P, Responder<R>)>> handler) {
        on_request_erased(method.name,
                          [handler = std::move(handler)](
                              const JsonValue& encoded, DecodeContext& context,
                              detail::ResponderCore& core) mutable -> core::Result<void> {
                              auto params = Codec<P>::decode(encoded, context);
                              if (!params) {
                                  return std::unexpected(std::move(params.error()));
                              }
                              handler(std::move(*params), Responder<R>{std::move(core)});
                              return {};
                          });
    }

    /// Registra o handler da notificação. Parâmetros que não decodificam são reportados ao
    /// `Tracer` e descartados.
    template <class P>
    void on_notification(Notification<P> notification,
                         std::type_identity_t<core::Callback<void(P)>> handler) {
        on_notification_erased(
            notification.name,
            [handler = std::move(handler)](const JsonValue& encoded,
                                           DecodeContext& context) mutable -> core::Result<void> {
                auto params = Codec<P>::decode(encoded, context);
                if (!params) {
                    return std::unexpected(std::move(params.error()));
                }
                handler(std::move(*params));
                return {};
            });
    }

    /// Requisição não tipada, para métodos de extensão iniciados por `_` (REQ-RPC-10).
    CallHandle call_raw(std::string_view method, const core::RawJson& params,
                        core::Callback<void(core::Result<core::RawJson>)> done);

    /// Notificação não tipada (REQ-RPC-10).
    [[nodiscard]] core::Result<void> notify_raw(std::string_view method,
                                                const core::RawJson& params);

    /// Recebe toda requisição sem handler registrado. Sem ele, o peer responde `-32601`.
    void on_request_fallback(
        core::Callback<void(std::string method, core::RawJson params, Responder<core::RawJson>)>
            handler);

    /// Recebe toda notificação sem handler registrado. Sem ele, ela é ignorada.
    void on_notification_fallback(
        core::Callback<void(std::string method, core::RawJson params)> handler);

    /// Chamado uma vez, por último, quando a conexão fecha, com o motivo (REQ-LIFE-5).
    void on_closed(core::Callback<void(core::Error)> handler);

    /// Fecha o transporte, invalida os responders, conclui as chamadas pendentes com `closed`
    /// em ordem crescente de ID e dispara `on_closed`. Idempotente.
    void close() noexcept;

    /// Verdadeiro entre `start()` e o fechamento.
    [[nodiscard]] bool is_open() const noexcept;

private:
    CallHandle call_erased(std::string_view method, detail::EncodeFn encode, detail::ResultFn done);
    core::Result<void> notify_erased(std::string_view method, detail::EncodeFn encode);
    void on_request_erased(std::string_view method, detail::RequestFn handler);
    void on_notification_erased(std::string_view method, detail::NotificationFn handler);

    std::shared_ptr<detail::PeerState> state_;
};

} // namespace acp::rpc
