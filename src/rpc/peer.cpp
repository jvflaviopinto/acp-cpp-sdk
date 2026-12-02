#include "acp/rpc/peer.hpp"

#include "acp/rpc/call_handle.hpp"
#include "acp/rpc/responder.hpp"

#include "core/json_impl.hpp"
#include "rpc/envelope.hpp"
#include "rpc/peer_state.hpp"

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace acp::rpc {

namespace detail {

namespace {

core::Error closed_error(std::string message) {
    return core::Error{.kind = core::ErrorKind::closed,
                       .message = std::move(message),
                       .code = std::nullopt,
                       .data = std::nullopt};
}

// `params` é sempre objeto no fio (seção 5.3): ausente vira `{}`.
bool normalize_params(JsonValue& params) {
    if (params.json.is_null()) {
        params.json = Json::object();
    }
    return params.json.is_object();
}

} // namespace

PeerState::PeerState(std::unique_ptr<transport::Transport> transport, PeerOptions options)
    : transport_(std::move(transport)), options_(std::move(options)),
      framer_(options_.limits.max_frame_bytes) {
    if (!options_.executor || !transport_) {
        std::fputs("acp-cpp: Peer exige transporte e PeerOptions::executor\n", stderr);
        std::abort();
    }
}

PeerState::~PeerState() {
    close(closed_error("Peer destruído"));
}

void PeerState::post(core::Callback<void()> task) {
    options_.executor(std::move(task));
}

void PeerState::start() {
    if (started_ || closed_) {
        return;
    }
    started_ = true;
    transport_->start(*this);
}

// --- Eventos do transporte ---------------------------------------------------------------

void PeerState::on_bytes(std::span<const std::byte> chunk) {
    const SerialChecker::Guard guard{serial_};
    if (closed_) {
        return;
    }
    std::vector<std::string> frames;
    auto fed = framer_.feed(chunk, frames);
    // Cada mensagem é despachada numa tarefa própria: a ordem de chegada é preservada pelo
    // executor FIFO (REQ-LIFE-7) e nenhum código do usuário roda dentro do evento.
    for (auto& frame : frames) {
        post([weak = weak_from_this(), frame = std::move(frame)] {
            if (auto self = weak.lock()) {
                const SerialChecker::Guard inner{self->serial_};
                self->dispatch(frame);
            }
        });
    }
    if (!fed) {
        post([weak = weak_from_this(), error = std::move(fed.error())]() mutable {
            if (auto self = weak.lock()) {
                const SerialChecker::Guard inner{self->serial_};
                self->close(std::move(error));
            }
        });
    }
}

void PeerState::on_eof() {
    const SerialChecker::Guard guard{serial_};
    if (closed_) {
        return;
    }
    post([weak = weak_from_this()] {
        if (auto self = weak.lock()) {
            const SerialChecker::Guard inner{self->serial_};
            self->handle_eof();
        }
    });
}

void PeerState::on_error(core::Error error) {
    const SerialChecker::Guard guard{serial_};
    if (closed_) {
        return;
    }
    post([weak = weak_from_this(), error = std::move(error)]() mutable {
        if (auto self = weak.lock()) {
            const SerialChecker::Guard inner{self->serial_};
            self->close(core::Error{.kind = core::ErrorKind::transport,
                                    .message = std::move(error.message),
                                    .code = std::nullopt,
                                    .data = std::nullopt});
        }
    });
}

void PeerState::handle_eof() {
    if (closed_) {
        return;
    }
    if (auto finished = framer_.finish(); !finished) {
        trace(TraceDirection::inbound, TraceKind::invalid_message, {}, std::nullopt, 0,
              finished.error().message);
        close(std::move(finished.error()));
        return;
    }
    close(closed_error("EOF do transporte"));
}

// --- Saída ---------------------------------------------------------------------------------

CallHandle PeerState::call(std::string_view method, EncodeFn encode, ResultFn done) {
    if (!started_) {
        post_failure(std::move(done), core::Error{.kind = core::ErrorKind::invalid_state,
                                                  .message = "call antes de start",
                                                  .code = std::nullopt,
                                                  .data = std::nullopt});
        return {};
    }
    if (closed_) {
        post_failure(std::move(done), closed_error("conexão fechada"));
        return {};
    }
    if (pending_.size() >= options_.limits.max_pending_calls) {
        post_failure(std::move(done), core::Error{.kind = core::ErrorKind::limit_exceeded,
                                                  .message = "max_pending_calls atingido",
                                                  .code = std::nullopt,
                                                  .data = std::nullopt});
        return {};
    }
    JsonValue params;
    encode(params);
    if (!normalize_params(params)) {
        post_failure(std::move(done), core::Error{.kind = core::ErrorKind::invalid_message,
                                                  .message = "params deve ser objeto",
                                                  .code = std::nullopt,
                                                  .data = std::nullopt});
        return {};
    }
    const std::int64_t id = next_id_;
    std::string frame = encode_request(id, method, params.json);
    if (transport_->queued_bytes() + frame.size() > options_.limits.max_outbound_queue_bytes) {
        post_failure(std::move(done), core::Error{.kind = core::ErrorKind::limit_exceeded,
                                                  .message = "max_outbound_queue_bytes atingido",
                                                  .code = std::nullopt,
                                                  .data = std::nullopt});
        return {};
    }
    ++next_id_;
    const std::optional<RequestId> request_id{RequestId{id}};
    trace(TraceDirection::outbound, TraceKind::request, method, request_id, frame.size(), {},
          frame);
    if (auto written = transport_->write(std::move(frame)); !written) {
        post_failure(std::move(done), std::move(written.error()));
        return {};
    }
    pending_.emplace(
        id, Pending{.method = std::string{method}, .done = std::move(done), .cancel_sent = false});
    return CallHandle{weak_from_this(), id};
}

core::Result<void> PeerState::notify(std::string_view method, EncodeFn encode) {
    if (!started_) {
        return core::make_error(core::ErrorKind::invalid_state, "notify antes de start");
    }
    if (closed_) {
        return core::make_error(core::ErrorKind::closed, "conexão fechada");
    }
    JsonValue params;
    encode(params);
    if (!normalize_params(params)) {
        return core::make_error(core::ErrorKind::invalid_message, "params deve ser objeto");
    }
    std::string frame = encode_notification(method, params.json);
    if (transport_->queued_bytes() + frame.size() > options_.limits.max_outbound_queue_bytes) {
        return core::make_error(core::ErrorKind::limit_exceeded,
                                "max_outbound_queue_bytes atingido");
    }
    return write_frame(std::move(frame), TraceKind::notification, method, std::nullopt);
}

core::Result<void> PeerState::write_frame(std::string frame, TraceKind kind,
                                          std::string_view method,
                                          const std::optional<RequestId>& id) {
    if (closed_) {
        return core::make_error(core::ErrorKind::closed, "conexão fechada");
    }
    trace(TraceDirection::outbound, kind, method, id, frame.size(), {}, frame);
    return transport_->write(std::move(frame));
}

void PeerState::reply_error(const RequestId* id, std::int64_t code,
                            const std::optional<Json>& data) {
    auto frame = encode_error(id, code, standard_message(code), data);
    const std::optional<RequestId> trace_id =
        id != nullptr ? std::optional<RequestId>{*id} : std::nullopt;
    send_best_effort(std::move(frame), TraceKind::error_response, {}, trace_id);
}

void PeerState::send_best_effort(std::string frame, TraceKind kind, std::string_view method,
                                 const std::optional<RequestId>& id) {
    // Respostas e cancelamentos não têm a quem devolver a falha: ela vai ao Tracer.
    if (auto written = write_frame(std::move(frame), kind, method, id); !written) {
        trace(TraceDirection::outbound, kind, method, id, 0, written.error().message);
    }
}

void PeerState::post_failure(ResultFn done, core::Error error) {
    post([weak = weak_from_this(), done = std::move(done), error = std::move(error)]() mutable {
        DecodeContext context;
        try {
            done(core::Result<const JsonValue*>{std::unexpected(std::move(error))}, context);
        } catch (...) {
            if (auto self = weak.lock()) {
                self->trace(TraceDirection::inbound, TraceKind::callback_exception, {},
                            std::nullopt, 0, "callback de call lançou exceção");
            }
        }
    });
}

// --- Entrada -------------------------------------------------------------------------------

void PeerState::dispatch(const std::string& frame) {
    if (closed_) {
        return;
    }
    Envelope env = parse_envelope(frame, options_.limits.max_json_depth);
    switch (env.kind) {
    case Envelope::Kind::request:
        if (env.id.has_value()) {
            handle_request(env, *env.id, frame);
        }
        break;
    case Envelope::Kind::notification:
        handle_notification(env, frame);
        break;
    case Envelope::Kind::response:
        handle_response(env, frame);
        break;
    case Envelope::Kind::invalid:
        handle_invalid(env, frame);
        break;
    }
}

void PeerState::handle_request(Envelope& env, const RequestId& request_id, std::string_view frame) {
    const RequestId& id = request_id;
    trace(TraceDirection::inbound, TraceKind::request, env.method, env.id, frame.size(), {}, frame);
    if (env.params_invalid) {
        Json data = Json::object();
        data["path"] = "";
        reply_error(&id, error_code::invalid_params,
                    std::optional<Json>{std::in_place, std::move(data)});
        return;
    }
    if (inflight_.contains(id)) {
        reply_error(&id, error_code::invalid_request);
        return;
    }
    if (inflight_.size() >= options_.limits.max_inflight_requests) {
        Json data = Json::object();
        data["reason"] = "overloaded";
        reply_error(&id, error_code::internal_error,
                    std::optional<Json>{std::in_place, std::move(data)});
        return;
    }
    std::shared_ptr<RequestFn> handler;
    std::shared_ptr<RawRequestFallback> fallback;
    if (auto it = request_handlers_.find(env.method); it != request_handlers_.end()) {
        handler = it->second;
    } else if (request_fallback_) {
        fallback = request_fallback_;
    } else {
        reply_error(&id, error_code::method_not_found);
        return;
    }

    const std::uint64_t generation = next_generation_++;
    inflight_.emplace(id, Inflight{.generation = generation,
                                   .method = env.method,
                                   .cancel_requested = false,
                                   .on_cancel = nullptr});
    ResponderCore core{weak_from_this(), id, generation};
    const JsonValue params{std::move(env.params)};
    DecodeContext context;
    try {
        if (handler) {
            if (auto accepted = (*handler)(params, context, core); !accepted) {
                core.release();
                if (responder_active(id, generation)) {
                    inflight_.erase(id);
                    std::optional<Json> data;
                    if (const auto& raw = accepted.error().data; raw.has_value()) {
                        data.emplace(core::detail::RawJsonAccess::to_json(raw.value()));
                    }
                    reply_error(&id, error_code::invalid_params, data);
                }
            }
        } else {
            (*fallback)(env.method, to_raw(params), Responder<core::RawJson>{std::move(core)});
        }
    } catch (...) {
        core.release();
        trace(TraceDirection::inbound, TraceKind::callback_exception, env.method, env.id, 0,
              "handler de requisição lançou exceção");
        if (responder_active(id, generation)) {
            inflight_.erase(id);
            reply_error(&id, error_code::internal_error);
        }
    }
    trace_warnings(context, env.method, env.id);
}

void PeerState::handle_notification(Envelope& env, std::string_view frame) {
    trace(TraceDirection::inbound, TraceKind::notification, env.method, std::nullopt, frame.size(),
          {}, frame);
    if (env.method == cancel_request_method) {
        handle_cancel_request(env.params);
        return;
    }
    if (env.params_invalid) {
        trace(TraceDirection::inbound, TraceKind::decode_error, env.method, std::nullopt, 0,
              "params não é objeto");
        return;
    }
    std::shared_ptr<NotificationFn> handler;
    if (auto it = notification_handlers_.find(env.method); it != notification_handlers_.end()) {
        handler = it->second;
    }
    const JsonValue params{std::move(env.params)};
    DecodeContext context;
    try {
        if (handler) {
            if (auto accepted = (*handler)(params, context); !accepted) {
                trace(TraceDirection::inbound, TraceKind::decode_error, env.method, std::nullopt, 0,
                      accepted.error().message);
            }
        } else if (auto fallback = notification_fallback_) {
            (*fallback)(env.method, to_raw(params));
        } else {
            trace(TraceDirection::inbound, TraceKind::ignored, env.method, std::nullopt, 0,
                  "notificação sem handler");
        }
    } catch (...) {
        trace(TraceDirection::inbound, TraceKind::callback_exception, env.method, std::nullopt, 0,
              "handler de notificação lançou exceção");
    }
    trace_warnings(context, env.method, std::nullopt);
}

void PeerState::handle_cancel_request(const Json& params) {
    std::optional<RequestId> target;
    if (const auto it = params.find("requestId"); it != params.end()) {
        if (it->is_string()) {
            target.emplace(it->get<std::string>());
        } else if (it->is_number_integer() && !it->is_number_unsigned()) {
            target.emplace(it->get<std::int64_t>());
        } else if (it->is_number_unsigned()
                   && it->get<std::uint64_t>()
                          <= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
            target.emplace(static_cast<std::int64_t>(it->get<std::uint64_t>()));
        }
    }
    auto it = target ? inflight_.find(*target) : inflight_.end();
    if (it == inflight_.end()) {
        trace(TraceDirection::inbound, TraceKind::ignored, cancel_request_method, target, 0,
              "cancelamento de requisição desconhecida ou já respondida");
        return;
    }
    if (it->second.cancel_requested) {
        return;
    }
    it->second.cancel_requested = true;
    auto fn = std::move(it->second.on_cancel);
    it->second.on_cancel = nullptr;
    if (fn) {
        try {
            fn();
        } catch (...) {
            trace(TraceDirection::inbound, TraceKind::callback_exception, cancel_request_method,
                  target, 0, "on_cancel lançou exceção");
        }
    }
}

void PeerState::handle_response(Envelope& env, std::string_view frame) {
    const std::size_t bytes = frame.size();
    const auto response_id = env.id ? env.id->integer() : std::nullopt;
    if (env.null_id || !response_id.has_value()) {
        trace(TraceDirection::inbound, TraceKind::unknown_response, {}, env.id, bytes,
              env.null_id ? "resposta de erro com id nulo" : "id de resposta desconhecido", frame);
        return;
    }
    const auto it = pending_.find(response_id.value());
    if (it == pending_.end()) {
        trace(TraceDirection::inbound, TraceKind::unknown_response, {}, env.id, bytes,
              "resposta sem chamada pendente", frame);
        return;
    }
    // A entrada sai da tabela antes de o callback rodar (REQ-LIFE-4).
    Pending entry = std::move(it->second);
    pending_.erase(it);
    trace(TraceDirection::inbound, env.error ? TraceKind::error_response : TraceKind::response,
          entry.method, env.id, bytes, {}, frame);
    DecodeContext context;
    try {
        if (env.error) {
            auto& remote = *env.error;
            core::Error error{.kind = remote.code == error_code::request_cancelled
                                          ? core::ErrorKind::cancelled
                                          : core::ErrorKind::remote,
                              .message = std::move(remote.message),
                              .code = remote.code,
                              .data = std::nullopt};
            if (remote.data.has_value()) {
                error.data = core::detail::RawJsonAccess::from_json(remote.data.value());
            }
            entry.done(core::Result<const JsonValue*>{std::unexpected(std::move(error))}, context);
        } else {
            const JsonValue result{std::move(env.result)};
            entry.done(core::Result<const JsonValue*>{&result}, context);
        }
    } catch (...) {
        trace(TraceDirection::inbound, TraceKind::callback_exception, entry.method, env.id, 0,
              "callback de call lançou exceção");
    }
    trace_warnings(context, entry.method, env.id);
}

void PeerState::handle_invalid(Envelope& env, std::string_view frame) {
    const std::size_t bytes = frame.size();
    if (env.parse_error) {
        ++stray_lines_;
        trace(TraceDirection::inbound, TraceKind::stray_line, {}, std::nullopt, bytes, env.reason,
              frame);
        if (options_.stray_line_policy == StrayLinePolicy::reply_parse_error) {
            reply_error(nullptr, error_code::parse_error);
        }
        if (stray_lines_ > options_.limits.max_stray_lines) {
            close(core::Error{.kind = core::ErrorKind::limit_exceeded,
                              .message = "max_stray_lines atingido",
                              .code = std::nullopt,
                              .data = std::nullopt});
        }
        return;
    }
    trace(TraceDirection::inbound, TraceKind::invalid_message, {}, env.id, bytes, env.reason,
          frame);
    if (env.response_like) {
        // Resposta malformada para uma chamada pendente conclui a chamada; nunca é respondida.
        if (const auto bad_id = env.id ? env.id->integer() : std::nullopt; bad_id.has_value()) {
            if (const auto it = pending_.find(bad_id.value()); it != pending_.end()) {
                auto done = std::move(it->second.done);
                pending_.erase(it);
                DecodeContext context;
                try {
                    done(core::Result<const JsonValue*>{std::unexpected(
                             core::Error{.kind = core::ErrorKind::invalid_message,
                                         .message = "resposta malformada: " + env.reason,
                                         .code = std::nullopt,
                                         .data = std::nullopt})},
                         context);
                } catch (...) {
                    trace(TraceDirection::inbound, TraceKind::callback_exception, {}, env.id, 0,
                          "callback de call lançou exceção");
                }
            }
        }
        return;
    }
    reply_error(env.id ? &*env.id : nullptr, env.code);
}

// --- Registro e fechamento -------------------------------------------------------------------

void PeerState::set_request_handler(std::string_view method, RequestFn handler) {
    request_handlers_[std::string{method}] = std::make_shared<RequestFn>(std::move(handler));
}

void PeerState::set_notification_handler(std::string_view method, NotificationFn handler) {
    notification_handlers_[std::string{method}] =
        std::make_shared<NotificationFn>(std::move(handler));
}

void PeerState::set_request_fallback(RawRequestFallback handler) {
    request_fallback_ =
        handler ? std::make_shared<RawRequestFallback>(std::move(handler)) : nullptr;
}

void PeerState::set_notification_fallback(RawNotificationFallback handler) {
    notification_fallback_ =
        handler ? std::make_shared<RawNotificationFallback>(std::move(handler)) : nullptr;
}

void PeerState::set_on_closed(core::Callback<void(core::Error)> handler) {
    on_closed_ = std::move(handler);
}

void PeerState::close(core::Error reason) noexcept {
    if (closed_) {
        return;
    }
    closed_ = true;
    try {
        transport_->close();
        inflight_.clear();
        auto pending = std::move(pending_);
        pending_.clear();
        // std::map: ordem crescente de ID (REQ-LIFE-5).
        for (auto& [id, entry] : pending) {
            post_failure(std::move(entry.done), closed_error("conexão fechada: " + reason.message));
        }
        if (on_closed_) {
            post([fn = std::move(on_closed_), reason = std::move(reason)]() mutable {
                try {
                    fn(std::move(reason));
                } catch (...) { // NOLINT(bugprone-empty-catch): REQ-RPC-7, conexão já fechada
                }
            });
            on_closed_ = nullptr;
        }
        // Solta capturas do usuário; handlers em execução seguram a própria cópia.
        request_handlers_.clear();
        notification_handlers_.clear();
        request_fallback_.reset();
        notification_fallback_.reset();
    } catch (...) { // NOLINT(bugprone-empty-catch): close() é noexcept
    }
}

// --- Handles -------------------------------------------------------------------------------

void PeerState::cancel_call(std::int64_t id) {
    const auto it = pending_.find(id);
    if (closed_ || it == pending_.end() || it->second.cancel_sent) {
        return;
    }
    it->second.cancel_sent = true;
    Json params = Json::object();
    params["requestId"] = id;
    send_best_effort(encode_notification(cancel_request_method, params), TraceKind::notification,
                     cancel_request_method, RequestId{id});
}

void PeerState::abandon_call(std::int64_t id) {
    const auto it = pending_.find(id);
    if (it == pending_.end()) {
        return;
    }
    auto done = std::move(it->second.done);
    pending_.erase(it);
    post_failure(std::move(done), core::Error{.kind = core::ErrorKind::cancelled,
                                              .message = "chamada abandonada",
                                              .code = std::nullopt,
                                              .data = std::nullopt});
}

bool PeerState::call_pending(std::int64_t id) const noexcept {
    return pending_.contains(id);
}

bool PeerState::responder_active(const RequestId& id, std::uint64_t generation) const {
    if (closed_) {
        return false;
    }
    const auto it = inflight_.find(id);
    return it != inflight_.end() && it->second.generation == generation;
}

void PeerState::respond_result(const RequestId& id, std::uint64_t generation, EncodeFn encode) {
    if (!responder_active(id, generation)) {
        return;
    }
    JsonValue result;
    encode(result);
    const auto method = std::move(inflight_.at(id).method);
    inflight_.erase(id);
    send_best_effort(encode_result(id, result.json), TraceKind::response, method, id);
}

void PeerState::respond_error(const RequestId& id, std::uint64_t generation, RpcError error) {
    if (!responder_active(id, generation)) {
        return;
    }
    const auto method = std::move(inflight_.at(id).method);
    inflight_.erase(id);
    std::optional<Json> data;
    if (error.data) {
        data = core::detail::RawJsonAccess::to_json(*error.data);
    }
    send_best_effort(encode_error(&id, error.code, error.message, data), TraceKind::error_response,
                     method, id);
}

void PeerState::dismiss_request(const RequestId& id, std::uint64_t generation) {
    if (!responder_active(id, generation)) {
        return;
    }
    const auto method = std::move(inflight_.at(id).method);
    inflight_.erase(id);
    trace(TraceDirection::outbound, TraceKind::ignored, method, id, 0,
          "resposta descartada por Responder::dismiss");
}

bool PeerState::cancel_requested(const RequestId& id, std::uint64_t generation) const {
    if (!responder_active(id, generation)) {
        return false;
    }
    return inflight_.at(id).cancel_requested;
}

void PeerState::set_on_cancel(const RequestId& id, std::uint64_t generation,
                              core::Callback<void()> fn) {
    if (!responder_active(id, generation)) {
        return;
    }
    auto& entry = inflight_.at(id);
    if (entry.cancel_requested) {
        // Mesma contenção do caminho síncrono: a exceção não sai pelo executor.
        post([weak = weak_from_this(), id, fn = std::move(fn)]() mutable {
            try {
                fn();
            } catch (...) {
                if (auto self = weak.lock()) {
                    self->trace(TraceDirection::inbound, TraceKind::callback_exception,
                                cancel_request_method, id, 0, "on_cancel lançou exceção");
                }
            }
        });
    } else {
        entry.on_cancel = std::move(fn);
    }
}

// --- Diagnóstico ---------------------------------------------------------------------------

void PeerState::trace(TraceDirection direction, TraceKind kind, std::string_view method,
                      const std::optional<RequestId>& id, std::size_t bytes,
                      std::string_view detail, std::string_view content) noexcept {
    ++sequence_;
    if (!options_.tracer) {
        return;
    }
    try {
        const TraceEvent event{.direction = direction,
                               .kind = kind,
                               .method = method,
                               .id = id,
                               .bytes = bytes,
                               .sequence = sequence_,
                               .detail = detail,
                               .content = options_.trace_content ? content : std::string_view{}};
        options_.tracer(event);
    } catch (...) { // NOLINT(bugprone-empty-catch): falha do Tracer não altera o fluxo (REQ-RPC-11)
    }
}

void PeerState::trace_warnings(const DecodeContext& context, std::string_view method,
                               const std::optional<RequestId>& id) noexcept {
    for (const auto& warning : context.warnings()) {
        trace(TraceDirection::inbound, TraceKind::decode_warning, method, id, 0, warning);
    }
}

// --- ResponderCore -------------------------------------------------------------------------

ResponderCore::ResponderCore(std::weak_ptr<PeerState> state, RequestId id,
                             std::uint64_t generation) noexcept
    : state_(std::move(state)), id_(std::move(id)), generation_(generation), completed_(false) {}

ResponderCore::ResponderCore(ResponderCore&& other) noexcept
    : state_(std::move(other.state_)), id_(std::move(other.id_)), generation_(other.generation_),
      completed_(other.completed_) {
    other.completed_ = true;
}

ResponderCore& ResponderCore::operator=(ResponderCore&& other) noexcept {
    if (this != &other) {
        abandon();
        state_ = std::move(other.state_);
        id_ = std::move(other.id_);
        generation_ = other.generation_;
        completed_ = other.completed_;
        other.completed_ = true;
    }
    return *this;
}

ResponderCore::~ResponderCore() {
    abandon();
}

void ResponderCore::resolve(core::Callback<void(JsonValue&)> encode) {
    if (completed_ || !id_) {
        return;
    }
    completed_ = true;
    if (auto state = state_.lock()) {
        const SerialChecker::Guard guard{state->serial()};
        state->respond_result(*id_, generation_, std::move(encode));
    }
}

void ResponderCore::reject(RpcError error) {
    if (completed_ || !id_) {
        return;
    }
    completed_ = true;
    if (auto state = state_.lock()) {
        const SerialChecker::Guard guard{state->serial()};
        state->respond_error(*id_, generation_, std::move(error));
    }
}

bool ResponderCore::cancel_requested() const noexcept {
    if (completed_ || !id_) {
        return false;
    }
    try {
        auto state = state_.lock();
        return state && state->cancel_requested(*id_, generation_);
    } catch (...) {
        return false;
    }
}

void ResponderCore::on_cancel(core::Callback<void()> fn) {
    if (completed_ || !id_) {
        return;
    }
    if (auto state = state_.lock()) {
        const SerialChecker::Guard guard{state->serial()};
        state->set_on_cancel(*id_, generation_, std::move(fn));
    }
}

void ResponderCore::dismiss() noexcept {
    if (completed_ || !id_) {
        return;
    }
    completed_ = true;
    try {
        if (auto state = state_.lock()) {
            const SerialChecker::Guard guard{state->serial()};
            state->dismiss_request(*id_, generation_);
        }
    } catch (...) { // NOLINT(bugprone-empty-catch): dismiss() é noexcept
    }
}

void ResponderCore::abandon() noexcept {
    if (completed_ || !id_) {
        return;
    }
    completed_ = true;
    try {
        if (auto state = state_.lock()) {
            const SerialChecker::Guard guard{state->serial()};
            state->respond_error(
                *id_, generation_,
                RpcError{.code = error_code::internal_error,
                         .message = std::string{standard_message(error_code::internal_error)},
                         .data = std::nullopt});
        }
    } catch (...) { // NOLINT(bugprone-empty-catch): destrutor não lança (REQ-RPC-6)
    }
}

} // namespace detail

// --- CallHandle ----------------------------------------------------------------------------

CallHandle::CallHandle(std::weak_ptr<detail::PeerState> state, std::int64_t id) noexcept
    : state_(std::move(state)), id_(id) {}

void CallHandle::cancel() {
    if (auto state = state_.lock()) {
        const detail::SerialChecker::Guard guard{state->serial()};
        state->cancel_call(id_);
    }
}

void CallHandle::abandon() {
    if (auto state = state_.lock()) {
        const detail::SerialChecker::Guard guard{state->serial()};
        state->abandon_call(id_);
    }
}

bool CallHandle::pending() const noexcept {
    auto state = state_.lock();
    return state && state->call_pending(id_);
}

// --- Peer ----------------------------------------------------------------------------------

Peer::Peer(std::unique_ptr<transport::Transport> transport, PeerOptions options)
    : state_(std::make_shared<detail::PeerState>(std::move(transport), std::move(options))) {}

Peer& Peer::operator=(Peer&& other) noexcept {
    if (this != &other) {
        close();
        state_ = std::move(other.state_);
    }
    return *this;
}

Peer::~Peer() {
    close();
}

void Peer::start() {
    const detail::SerialChecker::Guard guard{state_->serial()};
    state_->start();
}

CallHandle Peer::call_erased(std::string_view method, detail::EncodeFn encode,
                             detail::ResultFn done) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    return state_->call(method, std::move(encode), std::move(done));
}

core::Result<void> Peer::notify_erased(std::string_view method, detail::EncodeFn encode) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    return state_->notify(method, std::move(encode));
}

void Peer::on_request_erased(std::string_view method, detail::RequestFn handler) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    state_->set_request_handler(method, std::move(handler));
}

void Peer::on_notification_erased(std::string_view method, detail::NotificationFn handler) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    state_->set_notification_handler(method, std::move(handler));
}

CallHandle Peer::call_raw(std::string_view method, const core::RawJson& params,
                          core::Callback<void(core::Result<core::RawJson>)> done) {
    return call_erased(
        method, [&params](JsonValue& json) { assign_raw(json, params); },
        [done = std::move(done)](core::Result<const JsonValue*> result,
                                 DecodeContext& /*context*/) mutable {
            if (!result) {
                done(std::unexpected(std::move(result.error())));
                return;
            }
            done(to_raw(**result));
        });
}

core::Result<void> Peer::notify_raw(std::string_view method, const core::RawJson& params) {
    return notify_erased(method, [&params](JsonValue& json) { assign_raw(json, params); });
}

void Peer::on_request_fallback(
    core::Callback<void(std::string, core::RawJson, Responder<core::RawJson>)> handler) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    state_->set_request_fallback(std::move(handler));
}

void Peer::on_notification_fallback(core::Callback<void(std::string, core::RawJson)> handler) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    state_->set_notification_fallback(std::move(handler));
}

void Peer::on_closed(core::Callback<void(core::Error)> handler) {
    const detail::SerialChecker::Guard guard{state_->serial()};
    state_->set_on_closed(std::move(handler));
}

void Peer::close() noexcept {
    if (state_) {
        const detail::SerialChecker::Guard guard{state_->serial()};
        state_->close(detail::closed_error("fechado localmente"));
    }
}

bool Peer::is_open() const noexcept {
    return state_ && state_->is_open();
}

} // namespace acp::rpc
