#include "acp/agent/connection.hpp"
#include "acp/agent/connector.hpp"
#include "acp/agent/handlers.hpp"
#include "acp/agent/prompt_context.hpp"
#include "acp/schema/methods.hpp"

#include "agent/agent_state.hpp"
#include "core/json_impl.hpp"

#include <optional>
#include <utility>

namespace acp::agent {

namespace methods = schema::methods;

namespace {

core::Error closed_error() {
    return core::Error{.kind = core::ErrorKind::closed,
                       .message = "conexão fechada",
                       .code = std::nullopt,
                       .data = std::nullopt};
}

core::Error unsupported(std::string_view what) {
    return core::Error{.kind = core::ErrorKind::unsupported,
                       .message = "o cliente não anunciou " + std::string{what},
                       .code = std::nullopt,
                       .data = std::nullopt};
}

template <class T>
void fail_later(const detail::SharedExecutor& executor, core::Callback<void(core::Result<T>)> done,
                core::Error error) {
    if (!executor) {
        return;
    }
    (*executor)([done = std::move(done), error = std::move(error)]() mutable {
        done(std::unexpected(std::move(error)));
    });
}

rpc::RpcError invalid_request() {
    return rpc::RpcError{.code = rpc::error_code::invalid_request,
                         .message = "Invalid Request",
                         .data = std::nullopt};
}

// Seção 6.3: sessão desconhecida recebe -32002 com data.sessionId.
rpc::RpcError unknown_session(const schema::SessionId& id) {
    core::detail::Json data = core::detail::Json::object();
    data["sessionId"] = id.value();
    return rpc::RpcError{.code = rpc::error_code::resource_not_found,
                         .message = "Resource not found",
                         .data = core::detail::RawJsonAccess::from_json(data)};
}

enum class Gate { none, session };

template <class P>
const schema::SessionId* session_of(const P& params) {
    if constexpr (requires { params.session_id; }) {
        return &params.session_id;
    } else {
        return nullptr;
    }
}

} // namespace

schema::AgentCapabilities derive_capabilities(const Handlers& handlers,
                                              const schema::AgentCapabilities& extra) {
    schema::AgentCapabilities caps = extra;
    caps.load_session = bool(handlers.load_session);
    auto session = extra.session_capabilities.value_or(schema::SessionCapabilities{});
    session.list = handlers.list_sessions
                       ? std::optional<schema::SessionListCapabilities>{std::in_place}
                       : std::nullopt;
    session.resume = handlers.resume_session
                         ? std::optional<schema::SessionResumeCapabilities>{std::in_place}
                         : std::nullopt;
    session.close = handlers.close_session
                        ? std::optional<schema::SessionCloseCapabilities>{std::in_place}
                        : std::nullopt;
    session.delete_session = handlers.delete_session
                                 ? std::optional<schema::SessionDeleteCapabilities>{std::in_place}
                                 : std::nullopt;
    caps.session_capabilities = session;
    auto auth = extra.auth.value_or(schema::AgentAuthCapabilities{});
    auth.logout =
        handlers.logout ? std::optional<schema::LogoutCapabilities>{std::in_place} : std::nullopt;
    caps.auth = auth;
    return caps;
}

namespace detail {

void PromptCore::signal_cancel() {
    if (cancelled) {
        return;
    }
    cancelled = true;
    auto fn = std::move(on_cancel);
    on_cancel = nullptr;
    if (fn) {
        fn();
    }
}

AgentState::AgentState(std::unique_ptr<transport::Transport> transport, Handlers handlers_in,
                       Options options)
    : executor(std::make_shared<core::Executor>(std::move(options.executor))),
      tracer(options.tracer ? std::make_shared<rpc::Tracer>(std::move(options.tracer)) : nullptr),
      handlers(std::move(handlers_in)),
      capabilities(derive_capabilities(handlers, options.extra_capabilities)),
      agent_info(std::move(options.agent_info)), auth_methods(std::move(options.auth_methods)) {
    rpc::PeerOptions peer_options{
        .executor = [shared =
                         executor](core::Callback<void()> task) { (*shared)(std::move(task)); },
        .limits = options.limits,
        .stray_line_policy = options.stray_line_policy,
        .tracer = nullptr,
        .trace_content = options.trace_content};
    if (tracer) {
        peer_options.tracer = [shared = tracer](const rpc::TraceEvent& event) { (*shared)(event); };
    }
    peer = std::make_unique<rpc::Peer>(std::move(transport), std::move(peer_options));
}

void AgentState::forget_session(const std::string& id) {
    sessions.erase(id);
    prompts.erase(id);
}

namespace {

/// Registra um handler com a guarda de inicialização (REQ-ACP-12) e, se `gate` pedir, a de
/// sessão conhecida. `hook` vê o pedido e o resultado antes da resposta.
template <class P, class R, class Hook>
void serve(AgentState& state, rpc::Method<P, R> method, core::Callback<void(P, Reply<R>)>& handler,
           Gate gate, Hook hook) {
    if (!handler) {
        return;
    }
    state.peer->on_request(method, [weak = state.weak_from_this(), handler = std::move(handler),
                                    gate, hook](P params, rpc::Responder<R> responder) mutable {
        auto self = weak.lock();
        if (!self) {
            return;
        }
        if (!self->initialized) {
            responder.reject(invalid_request());
            return;
        }
        if (gate == Gate::session) {
            if (const auto* id = session_of(params);
                id != nullptr && !self->sessions.contains(id->value())) {
                responder.reject(unknown_session(*id));
                return;
            }
        }
        core::Callback<void(const R&)> on_resolve = [weak, hook,
                                                     request = params](const R& result) mutable {
            if (auto agent = weak.lock()) {
                hook(*agent, request, result);
            }
        };
        handler(std::move(params), Reply<R>{std::move(responder), std::move(on_resolve)});
    });
}

constexpr auto no_hook = [](AgentState& /*agent*/, const auto& /*request*/,
                            const auto& /*result*/) {};

} // namespace

void AgentState::register_handlers() {
    const std::weak_ptr<AgentState> weak = weak_from_this();
    auto& p = *peer;

    p.on_request(
        methods::agent::initialize, [weak](schema::InitializeRequest request,
                                           rpc::Responder<schema::InitializeResponse> responder) {
            auto self = weak.lock();
            if (!self) {
                return;
            }
            if (self->initialized) {
                responder.reject(invalid_request());
                return;
            }
            self->initialized = true;
            self->init = std::move(request);
            // Responde a maior versão suportada; o cliente decide se a aceita.
            schema::InitializeResponse response{
                .protocol_version = 1,
                .agent_capabilities = self->capabilities,
                .auth_methods =
                    self->auth_methods.empty() ? std::nullopt : std::optional{self->auth_methods},
                .agent_info = self->agent_info,
                .meta = std::nullopt};
            responder.resolve(response);
            if (self->handlers.initialized) {
                self->handlers.initialized(self->init);
            }
        });

    // Antes de initialize, toda requisição recebe -32600 (REQ-ACP-12); depois, método sem
    // handler recebe -32601.
    p.on_request_fallback([weak](std::string /*method*/, core::RawJson /*params*/,
                                 rpc::Responder<core::RawJson> responder) {
        auto self = weak.lock();
        if (self && !self->initialized) {
            responder.reject(invalid_request());
            return;
        }
        responder.reject(rpc::RpcError{.code = rpc::error_code::method_not_found,
                                       .message = "Method not found",
                                       .data = std::nullopt});
    });

    serve(*this, methods::agent::authenticate, handlers.authenticate, Gate::none, no_hook);
    serve(*this, methods::agent::logout, handlers.logout, Gate::none, no_hook);
    serve(*this, methods::agent::session_new, handlers.new_session, Gate::none,
          [](AgentState& agent, const schema::NewSessionRequest& /*request*/,
             const schema::NewSessionResponse& result) {
              agent.sessions.insert(result.session_id.value());
          });
    serve(*this, methods::agent::session_load, handlers.load_session, Gate::none,
          [](AgentState& agent, const schema::LoadSessionRequest& request,
             const schema::LoadSessionResponse& /*result*/) {
              agent.sessions.insert(request.session_id.value());
          });
    serve(*this, methods::agent::session_resume, handlers.resume_session, Gate::none,
          [](AgentState& agent, const schema::ResumeSessionRequest& request,
             const schema::ResumeSessionResponse& /*result*/) {
              agent.sessions.insert(request.session_id.value());
          });
    serve(*this, methods::agent::session_list, handlers.list_sessions, Gate::none, no_hook);
    serve(*this, methods::agent::session_close, handlers.close_session, Gate::session,
          [](AgentState& agent, const schema::CloseSessionRequest& request,
             const schema::CloseSessionResponse& /*result*/) {
              agent.forget_session(request.session_id.value());
          });
    serve(*this, methods::agent::session_delete, handlers.delete_session, Gate::none,
          [](AgentState& agent, const schema::DeleteSessionRequest& request,
             const schema::DeleteSessionResponse& /*result*/) {
              agent.forget_session(request.session_id.value());
          });
    serve(*this, methods::agent::session_set_mode, handlers.set_mode, Gate::session, no_hook);
    serve(*this, methods::agent::session_set_config_option, handlers.set_config_option,
          Gate::session, no_hook);

    if (handlers.prompt) {
        p.on_request(methods::agent::session_prompt,
                     [weak, handler = std::move(handlers.prompt)](
                         schema::PromptRequest request,
                         rpc::Responder<schema::PromptResponse> responder) mutable {
                         auto self = weak.lock();
                         if (!self) {
                             return;
                         }
                         if (!self->initialized) {
                             responder.reject(invalid_request());
                             return;
                         }
                         if (!self->sessions.contains(request.session_id.value())) {
                             responder.reject(unknown_session(request.session_id));
                             return;
                         }
                         auto core = std::make_shared<PromptCore>();
                         core->agent = weak;
                         core->executor = self->executor;
                         core->session_id = request.session_id;
                         core->responder = std::move(responder);
                         core->responder.on_cancel([core_weak = std::weak_ptr<PromptCore>(core)] {
                             if (auto prompt = core_weak.lock()) {
                                 prompt->signal_cancel();
                             }
                         });
                         self->prompts[request.session_id.value()] = core;
                         handler(std::move(request), PromptContext{core});
                     });
    }

    // REQ-ACP-13: session/cancel marca o contexto do turno da sessão.
    p.on_notification(methods::agent::session_cancel, [weak](schema::CancelNotification note) {
        auto self = weak.lock();
        if (!self || !self->initialized) {
            return;
        }
        const auto it = self->prompts.find(note.session_id.value());
        if (it == self->prompts.end()) {
            return;
        }
        if (auto prompt = it->second.lock()) {
            prompt->signal_cancel();
        }
    });
}

} // namespace detail

// --- PromptContext --------------------------------------------------------------------------

PromptContext::PromptContext(std::shared_ptr<detail::PromptCore> core) noexcept
    : core_(std::move(core)) {}

PromptContext& PromptContext::operator=(PromptContext&& other) noexcept {
    if (this != &other) {
        PromptContext discarded{std::move(*this)};
        core_ = std::move(other.core_);
    }
    return *this;
}

PromptContext::~PromptContext() {
    // REQ-ACP-14: turno cancelado e abandonado responde cancelled, não erro.
    try {
        if (core_ && !core_->responder.completed() && core_->cancelled) {
            finish(schema::StopReason::cancelled);
        }
    } catch (...) { // NOLINT(bugprone-empty-catch): destrutor não lança
    }
}

const schema::SessionId& PromptContext::session_id() const noexcept {
    return core_->session_id;
}

core::Result<void> PromptContext::update(schema::SessionUpdate update) {
    return connection().update(schema::SessionNotification{
        .session_id = core_->session_id, .update = std::move(update), .meta = std::nullopt});
}

rpc::CallHandle PromptContext::request_permission(
    schema::RequestPermissionRequest request,
    core::Callback<void(core::Result<schema::RequestPermissionResponse>)> done) {
    request.session_id = core_->session_id;
    return connection().request_permission(std::move(request), std::move(done));
}

bool PromptContext::cancelled() const noexcept {
    return core_ && core_->cancelled;
}

void PromptContext::on_cancel(core::Callback<void()> fn) {
    if (!core_) {
        return;
    }
    if (core_->cancelled) {
        (*core_->executor)(std::move(fn));
    } else {
        core_->on_cancel = std::move(fn);
    }
}

void PromptContext::finish(schema::StopReason stop_reason) {
    finish(schema::PromptResponse{.stop_reason = stop_reason, .meta = std::nullopt});
}

void PromptContext::finish(schema::PromptResponse response) {
    if (!core_ || core_->responder.completed()) {
        return;
    }
    core_->responder.resolve(response);
    if (auto agent = core_->agent.lock()) {
        const auto it = agent->prompts.find(core_->session_id.value());
        if (it != agent->prompts.end() && it->second.lock() == core_) {
            agent->prompts.erase(it);
        }
    }
}

void PromptContext::reject(rpc::RpcError error) {
    if (!core_ || core_->responder.completed()) {
        return;
    }
    if (core_->cancelled) {
        finish(schema::StopReason::cancelled); // REQ-ACP-14
        return;
    }
    core_->responder.reject(std::move(error));
}

bool PromptContext::completed() const noexcept {
    return !core_ || core_->responder.completed();
}

Connection PromptContext::connection() const noexcept {
    return core_ ? Connection{core_->agent, core_->executor} : Connection{};
}

// --- Connection -----------------------------------------------------------------------------

Connection::Connection(std::weak_ptr<detail::AgentState> state) noexcept
    : state_(std::move(state)) {
    if (auto locked = state_.lock()) {
        executor_ = locked->executor;
    }
}

Connection::Connection(std::weak_ptr<detail::AgentState> state,
                       std::shared_ptr<core::Executor> executor) noexcept
    : state_(std::move(state)), executor_(std::move(executor)) {}

schema::ClientCapabilities Connection::client_capabilities() const {
    auto state = state_.lock();
    if (!state) {
        return {};
    }
    return state->init.client_capabilities.value_or(schema::ClientCapabilities{});
}

std::optional<schema::Implementation> Connection::client_info() const {
    auto state = state_.lock();
    return state ? state->init.client_info : std::nullopt;
}

bool Connection::initialized() const noexcept {
    auto state = state_.lock();
    return state && state->initialized;
}

core::Result<void> Connection::update(schema::SessionNotification notification) {
    auto state = state_.lock();
    if (!state) {
        return std::unexpected(closed_error());
    }
    return state->peer->notify(methods::client::session_update, notification);
}

namespace {

// Encaminha uma chamada ao cliente se `allowed`; senão conclui com unsupported sem enviar bytes.
// Depois do fim da conexão, conclui com `closed` pelo executor guardado no handle (REQ-LIFE-4).
template <class P, class R>
rpc::CallHandle call_client(const std::weak_ptr<detail::AgentState>& weak,
                            const detail::SharedExecutor& executor, rpc::Method<P, R> method,
                            const P& params, bool (*allowed)(const schema::ClientCapabilities&),
                            const char* capability, core::Callback<void(core::Result<R>)> done) {
    auto state = weak.lock();
    if (!state) {
        if (executor) {
            fail_later(executor, std::move(done), closed_error());
        }
        return {};
    }
    const auto caps = state->init.client_capabilities.value_or(schema::ClientCapabilities{});
    if (allowed != nullptr && !allowed(caps)) {
        fail_later(state->executor, std::move(done), unsupported(capability));
        return {};
    }
    return state->peer->call(method, params, std::move(done));
}

bool can_read(const schema::ClientCapabilities& caps) {
    return caps.fs && caps.fs->read_text_file.value_or(false);
}
bool can_write(const schema::ClientCapabilities& caps) {
    return caps.fs && caps.fs->write_text_file.value_or(false);
}
bool can_terminal(const schema::ClientCapabilities& caps) {
    return caps.terminal.value_or(false);
}
bool can_elicit(const schema::ClientCapabilities& caps) {
    return caps.elicitation.has_value();
}

} // namespace

rpc::CallHandle Connection::request_permission(
    schema::RequestPermissionRequest request,
    core::Callback<void(core::Result<schema::RequestPermissionResponse>)> done) {
    return call_client(state_, executor_, methods::client::session_request_permission, request,
                       nullptr, "", std::move(done));
}

void Connection::read_text_file(
    schema::ReadTextFileRequest request,
    core::Callback<void(core::Result<schema::ReadTextFileResponse>)> done) {
    call_client(state_, executor_, methods::client::fs_read_text_file, request, &can_read,
                "fs.readTextFile", std::move(done));
}

void Connection::write_text_file(
    schema::WriteTextFileRequest request,
    core::Callback<void(core::Result<schema::WriteTextFileResponse>)> done) {
    call_client(state_, executor_, methods::client::fs_write_text_file, request, &can_write,
                "fs.writeTextFile", std::move(done));
}

void Connection::create_terminal(
    schema::CreateTerminalRequest request,
    core::Callback<void(core::Result<schema::CreateTerminalResponse>)> done) {
    call_client(state_, executor_, methods::client::terminal_create, request, &can_terminal,
                "terminal", std::move(done));
}

void Connection::terminal_output(
    schema::TerminalOutputRequest request,
    core::Callback<void(core::Result<schema::TerminalOutputResponse>)> done) {
    call_client(state_, executor_, methods::client::terminal_output, request, &can_terminal,
                "terminal", std::move(done));
}

void Connection::wait_for_terminal_exit(
    schema::WaitForTerminalExitRequest request,
    core::Callback<void(core::Result<schema::WaitForTerminalExitResponse>)> done) {
    call_client(state_, executor_, methods::client::terminal_wait_for_exit, request, &can_terminal,
                "terminal", std::move(done));
}

void Connection::kill_terminal(
    schema::KillTerminalRequest request,
    core::Callback<void(core::Result<schema::KillTerminalResponse>)> done) {
    call_client(state_, executor_, methods::client::terminal_kill, request, &can_terminal,
                "terminal", std::move(done));
}

void Connection::release_terminal(
    schema::ReleaseTerminalRequest request,
    core::Callback<void(core::Result<schema::ReleaseTerminalResponse>)> done) {
    call_client(state_, executor_, methods::client::terminal_release, request, &can_terminal,
                "terminal", std::move(done));
}

rpc::CallHandle Connection::create_elicitation(
    schema::CreateElicitationRequest request,
    core::Callback<void(core::Result<schema::CreateElicitationResponse>)> done) {
    return call_client(state_, executor_, methods::client::elicitation_create, request, &can_elicit,
                       "elicitation", std::move(done));
}

core::Result<void>
Connection::complete_elicitation(schema::CompleteElicitationNotification notification) {
    auto state = state_.lock();
    if (!state) {
        return std::unexpected(closed_error());
    }
    if (!can_elicit(state->init.client_capabilities.value_or(schema::ClientCapabilities{}))) {
        return std::unexpected(unsupported("elicitation"));
    }
    return state->peer->notify(methods::client::elicitation_complete, notification);
}

rpc::Peer* Connection::peer() const noexcept {
    auto state = state_.lock();
    return state ? state->peer.get() : nullptr;
}

// --- Connector ------------------------------------------------------------------------------

Connector::Connector(std::unique_ptr<transport::Transport> transport, Handlers handlers,
                     Options options)
    : state_(std::make_shared<detail::AgentState>(std::move(transport), std::move(handlers),
                                                  std::move(options))) {
    state_->register_handlers();
}

Connector& Connector::operator=(Connector&& other) noexcept {
    if (this != &other) {
        close();
        state_ = std::move(other.state_);
    }
    return *this;
}

Connector::~Connector() {
    close();
}

const schema::AgentCapabilities& Connector::capabilities() const noexcept {
    return state_->capabilities;
}

void Connector::start() {
    state_->peer->start();
}

Connection Connector::connection() const noexcept {
    return Connection{state_};
}

rpc::Peer& Connector::peer() noexcept {
    return *state_->peer;
}

void Connector::on_closed(core::Callback<void(core::Error)> fn) {
    state_->peer->on_closed(std::move(fn));
}

void Connector::close() noexcept {
    if (state_) {
        state_->peer->close();
    }
}

bool Connector::is_open() const noexcept {
    return state_ && state_->peer->is_open();
}

} // namespace acp::agent
