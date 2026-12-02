#pragma once

#include "acp/asio/config.hpp"
#include "acp/client/connection.hpp"
#include "acp/client/connector.hpp"
#include "acp/client/session.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/rpc/call_handle.hpp"
#include "acp/rpc/method.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/schema/schema.hpp"

#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace acp::asio {

/// O que o sinal de cancelamento do Asio faz com uma chamada (REQ-ASIO-6).
enum class CancelMode {
    cancel_request, ///< `CallHandle::cancel()`: envia `$/cancel_request` e espera a resposta.
    abandon         ///< `CallHandle::abandon()`: conclui já com `cancelled`.
};

namespace detail {

/// Estado de uma operação em curso: o handler, o trabalho pendente no executor dele e o
/// cancelamento. Só o `strand` toca nos campos depois do início.
template <class Handler, class Work>
struct AsyncOpState {
    AsyncOpState(Handler h, Work w) : handler(std::move(h)), work(std::move(w)) {}

    std::optional<Handler> handler;
    std::optional<Work> work;
    core::Callback<void()> cancel;
    bool cancel_requested = false;
};

/// Inicia uma operação do SDK com um completion token (REQ-ASIO-3). `start` recebe o callback
/// de conclusão e devolve a ação de cancelamento, ou vazio. Tudo roda no `strand`; o handler
/// conclui no executor associado a ele, que fica com trabalho pendente até a conclusão.
///
/// Se a iniciação já roda no `strand`, `start` roda nela mesma; senão, é postado. O objeto que
/// `start` referencia (conector, conexão, sessão ou Peer) precisa viver até a operação começar.
///
/// O slot de cancelamento é ligado na iniciação, na thread de quem emite o sinal, e o sinal só
/// é repassado ao `strand`: um cancelamento emitido antes de a operação começar não se perde.
template <class T, class Token, class Start>
auto async_op(Strand strand, Start start, Token&& token) {
    return net::async_initiate<Token, void(core::Result<T>)>(
        [](auto initial_handler, Strand op_strand, Start op_start) {
            using Handler = std::decay_t<decltype(initial_handler)>;
            auto slot = net::get_associated_cancellation_slot(initial_handler);
            // Executor com trabalho rastreado: enquanto existir, o contexto do handler não para.
            auto work = net::prefer(net::get_associated_executor(initial_handler, op_strand),
                                    net::execution::outstanding_work.tracked);
            using State = AsyncOpState<Handler, decltype(work)>;
            auto state = std::make_shared<State>(std::move(initial_handler), std::move(work));
            if (slot.is_connected()) {
                slot.assign([strand = op_strand,
                             weak = std::weak_ptr<State>(state)](net::cancellation_type /*type*/) {
                    net::post(strand, [weak] {
                        auto op = weak.lock();
                        if (!op || !op->handler.has_value()) {
                            return;
                        }
                        if (op->cancel) {
                            auto fn = std::move(op->cancel);
                            op->cancel = nullptr;
                            fn();
                        } else {
                            op->cancel_requested = true;
                        }
                    });
                });
            }
            auto run = [strand = op_strand, slot, state, start = std::move(op_start)]() mutable {
                core::Callback<void(core::Result<T>)> done =
                    [strand, slot, state](core::Result<T> result) mutable {
                        if (!state->handler.has_value()) {
                            return;
                        }
                        if (slot.is_connected()) {
                            slot.clear();
                        }
                        Handler completion = std::move(*state->handler);
                        state->handler.reset();
                        state->cancel = nullptr;
                        auto executor = net::get_associated_executor(completion, strand);
                        net::dispatch(executor, [handler = std::move(completion),
                                                 result = std::move(result)]() mutable {
                            std::move(handler)(std::move(result));
                        });
                        state->work.reset(); // solta o trabalho depois de entregar a conclusão
                    };
                core::Callback<void()> cancel = start(std::move(done));
                if (!cancel || !state->handler.has_value()) {
                    return;
                }
                if (state->cancel_requested) {
                    cancel();
                } else {
                    state->cancel = std::move(cancel);
                }
            };
            if (op_strand.running_in_this_thread()) {
                run();
            } else {
                net::post(op_strand, std::move(run));
            }
        },
        token, std::move(strand), std::move(start));
}

} // namespace detail

/// `initialize` com completion token; conclui com a `Connection`.
template <class Token>
auto async_initialize(Strand strand, client::Connector& connector, schema::Implementation info,
                      Token&& token) {
    return detail::async_op<client::Connection>(
        strand,
        [&connector, info = std::move(info)](
            core::Callback<void(core::Result<client::Connection>)> done) mutable {
            connector.initialize(std::move(info), std::move(done));
            return core::Callback<void()>{};
        },
        std::forward<Token>(token));
}

/// `session/new` com completion token.
template <class Token>
auto async_new_session(Strand strand, client::Connection& connection,
                       schema::NewSessionRequest request, Token&& token) {
    return detail::async_op<client::Session>(
        strand,
        [&connection, request = std::move(request)](
            core::Callback<void(core::Result<client::Session>)> done) mutable {
            connection.new_session(std::move(request), std::move(done));
            return core::Callback<void()>{};
        },
        std::forward<Token>(token));
}

/// `session/prompt` com completion token. O sinal de cancelamento vira
/// `PromptHandle::cancel()`: o turno termina pela resposta do agente (REQ-ACP-6).
template <class Token>
auto async_prompt(Strand strand, client::Session& session,
                  std::vector<schema::ContentBlock> content, Token&& token) {
    return detail::async_op<schema::PromptResponse>(
        strand,
        [&session, content = std::move(content)](
            core::Callback<void(core::Result<schema::PromptResponse>)> done) mutable {
            auto handle = session.prompt(std::move(content), std::move(done));
            return core::Callback<void()>{[handle]() mutable { handle.cancel(); }};
        },
        std::forward<Token>(token));
}

/// Chamada tipada no `Peer` com completion token; o cancelamento segue `mode` (REQ-ASIO-6).
template <class P, class R, class Token>
auto async_call(Strand strand, rpc::Peer& peer, rpc::Method<P, R> method, P params, CancelMode mode,
                Token&& token) {
    return detail::async_op<R>(
        strand,
        [&peer, method, params = std::move(params),
         mode](core::Callback<void(core::Result<R>)> done) mutable {
            auto handle =
                std::make_shared<rpc::CallHandle>(peer.call(method, params, std::move(done)));
            return core::Callback<void()>{[handle, mode] {
                if (mode == CancelMode::abandon) {
                    handle->abandon();
                } else {
                    handle->cancel();
                }
            }};
        },
        std::forward<Token>(token));
}

} // namespace acp::asio
