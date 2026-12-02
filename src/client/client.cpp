#include "acp/client/connection.hpp"
#include "acp/client/connector.hpp"
#include "acp/client/handlers.hpp"
#include "acp/client/reducer.hpp"
#include "acp/client/session.hpp"
#include "acp/schema/methods.hpp"

#include "client/client_state.hpp"

#include <utility>

namespace acp::client {

namespace methods = schema::methods;

namespace {

core::Error unsupported(std::string_view what) {
    return core::Error{.kind = core::ErrorKind::unsupported,
                       .message = "o agente não anunciou " + std::string{what},
                       .code = std::nullopt,
                       .data = std::nullopt};
}

core::Error closed_error() {
    return core::Error{.kind = core::ErrorKind::closed,
                       .message = "conexão fechada",
                       .code = std::nullopt,
                       .data = std::nullopt};
}

/// Conclui `done` com `error` pelo executor: nenhum callback roda dentro da chamada (REQ-LIFE-3).
template <class T>
void fail_later(const detail::SharedExecutor& executor, core::Callback<void(core::Result<T>)> done,
                core::Error error) {
    (*executor)([done = std::move(done), error = std::move(error)]() mutable {
        done(std::unexpected(std::move(error)));
    });
}

// REQ-ACP-3: blocos de imagem, áudio e recurso embutido exigem capability do agente.
std::optional<core::Error> check_prompt(const schema::AgentCapabilities& caps,
                                        const std::vector<schema::ContentBlock>& content) {
    const auto prompt = caps.prompt_capabilities.value_or(schema::PromptCapabilities{});
    for (const auto& block : content) {
        if (std::holds_alternative<schema::ImageContent>(block) && !prompt.image.value_or(false)) {
            return unsupported("promptCapabilities.image");
        }
        if (std::holds_alternative<schema::AudioContent>(block) && !prompt.audio.value_or(false)) {
            return unsupported("promptCapabilities.audio");
        }
        if (std::holds_alternative<schema::EmbeddedResource>(block)
            && !prompt.embedded_context.value_or(false)) {
            return unsupported("promptCapabilities.embeddedContext");
        }
    }
    return std::nullopt;
}

// REQ-ACP-3: servidores MCP por HTTP ou SSE exigem capability do agente.
std::optional<core::Error> check_mcp(const schema::AgentCapabilities& caps,
                                     const std::vector<schema::McpServer>& servers) {
    const auto mcp = caps.mcp_capabilities.value_or(schema::McpCapabilities{});
    for (const auto& server : servers) {
        if (std::holds_alternative<schema::McpServerHttp>(server) && !mcp.http.value_or(false)) {
            return unsupported("mcpCapabilities.http");
        }
        if (std::holds_alternative<schema::McpServerSse>(server) && !mcp.sse.value_or(false)) {
            return unsupported("mcpCapabilities.sse");
        }
    }
    return std::nullopt;
}

schema::SessionCapabilities session_caps(const schema::AgentCapabilities& caps) {
    return caps.session_capabilities.value_or(schema::SessionCapabilities{});
}

void fill_session(SessionState& state, const std::optional<schema::SessionModeState>& modes,
                  const std::optional<std::vector<schema::SessionConfigOption>>& options) {
    if (modes) {
        state.modes = modes;
        state.current_mode = modes->current_mode_id;
    }
    if (options) {
        state.config_options = *options;
    }
}

} // namespace

schema::ClientCapabilities derive_capabilities(const Handlers& handlers,
                                               const schema::ClientCapabilities& extra) {
    schema::ClientCapabilities caps = extra;
    caps.fs = schema::FileSystemCapabilities{.read_text_file = bool(handlers.read_text_file),
                                             .write_text_file = bool(handlers.write_text_file),
                                             .meta = std::nullopt};
    caps.terminal = bool(handlers.terminal_create) && bool(handlers.terminal_output)
                    && bool(handlers.terminal_release) && bool(handlers.terminal_wait_for_exit)
                    && bool(handlers.terminal_kill);
    if (handlers.elicitation_create) {
        caps.elicitation =
            schema::ElicitationCapabilities{.form = schema::ElicitationFormCapabilities{},
                                            .url = schema::ElicitationUrlCapabilities{},
                                            .meta = std::nullopt};
    } else {
        caps.elicitation.reset();
    }
    return caps;
}

namespace detail {

// --- PermissionCore -------------------------------------------------------------------------

void PermissionCore::respond(schema::RequestPermissionOutcome outcome) {
    if (responder.completed()) {
        return;
    }
    responder.resolve(
        schema::RequestPermissionResponse{.outcome = std::move(outcome), .meta = std::nullopt});
}

void PermissionCore::signal_cancel(bool deferred) {
    if (cancel_signalled) {
        return;
    }
    cancel_signalled = true;
    auto fn = std::move(on_cancel);
    on_cancel = nullptr;
    if (!fn) {
        return;
    }
    if (deferred) {
        (*executor)(std::move(fn));
    } else {
        fn();
    }
}

// --- ClientState ----------------------------------------------------------------------------

ClientState::ClientState(std::unique_ptr<transport::Transport> transport, Handlers handlers_in,
                         Options options)
    : executor(std::make_shared<core::Executor>(std::move(options.executor))),
      tracer(options.tracer ? std::make_shared<rpc::Tracer>(std::move(options.tracer)) : nullptr),
      handlers(std::move(handlers_in)),
      capabilities(derive_capabilities(handlers, options.extra_capabilities)) {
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

void ClientState::post(core::Callback<void()> task) {
    (*executor)(std::move(task));
}

void ClientState::note(std::string_view detail) noexcept {
    if (!tracer) {
        return;
    }
    try {
        (*tracer)(rpc::TraceEvent{.direction = rpc::TraceDirection::inbound,
                                  .kind = rpc::TraceKind::protocol_note,
                                  .method = methods::client::session_update.name,
                                  .id = std::nullopt,
                                  .bytes = 0,
                                  .sequence = 0,
                                  .detail = detail,
                                  .content = {}});
    } catch (...) { // NOLINT(bugprone-empty-catch): falha do Tracer não altera o fluxo
    }
}

std::shared_ptr<SessionCore> ClientState::make_session(const schema::SessionId& id) {
    auto core = std::make_shared<SessionCore>();
    core->client = weak_from_this();
    core->executor = executor;
    core->id = id;
    sessions[id.value()] = core;
    return core;
}

void ClientState::route_update(schema::SessionNotification notification) {
    const auto it = sessions.find(notification.session_id.value());
    std::shared_ptr<SessionCore> core = it != sessions.end() ? it->second.lock() : nullptr;
    if (!core) {
        if (it != sessions.end()) {
            sessions.erase(it);
        }
        // REQ-ACP-4: sessão que o cliente não criou nunca é erro fatal.
        if (handlers.unrouted_update) {
            handlers.unrouted_update(std::move(notification));
        } else {
            note("update de sessão desconhecida ignorado");
        }
        return;
    }
    if (!core->state.turn.active && core->state.turn.generation > 0) {
        note("update recebido depois do fim do turno"); // REQ-ACP-8
    }
    core->state = client::apply(std::move(core->state), notification.update);
    if (core->on_update) {
        // O callback pode trocar ou apagar a si mesmo por Session::on_update: roda uma cópia
        // própria, que só volta ao lugar se não houve troca.
        auto running = std::move(core->on_update);
        core->on_update = nullptr;
        const auto generation = ++core->on_update_generation;
        running(notification.update, core->state);
        if (core->on_update_generation == generation) {
            core->on_update = std::move(running);
        }
    }
}

void ClientState::register_handlers() {
    const std::weak_ptr<ClientState> weak = weak_from_this();
    auto& p = *peer;

    p.on_notification(methods::client::session_update,
                      [weak](schema::SessionNotification notification) {
                          if (auto self = weak.lock()) {
                              self->route_update(std::move(notification));
                          }
                      });

    if (handlers.request_permission) {
        p.on_request(methods::client::session_request_permission,
                     [weak, handler = std::move(handlers.request_permission)](
                         schema::RequestPermissionRequest request,
                         rpc::Responder<schema::RequestPermissionResponse> responder) mutable {
                         auto self = weak.lock();
                         if (!self) {
                             return; // conexão em destruição: o Responder responde por abandono
                         }
                         auto core = std::make_shared<PermissionCore>();
                         core->client = weak;
                         core->executor = self->executor;
                         core->responder = std::move(responder);
                         // REQ-ACP-9: $/cancel_request do agente fecha o diálogo.
                         core->responder.on_cancel(
                             [core_weak = std::weak_ptr<PermissionCore>(core)] {
                                 if (auto permission = core_weak.lock()) {
                                     permission->signal_cancel(false);
                                 }
                             });
                         if (auto it = self->sessions.find(request.session_id.value());
                             it != self->sessions.end()) {
                             if (auto session = it->second.lock()) {
                                 session->permissions.push_back(core);
                             }
                         }
                         handler(std::move(request), PermissionResponder{core});
                     });
    }
    if (handlers.read_text_file) {
        p.on_request(methods::client::fs_read_text_file, std::move(handlers.read_text_file));
    }
    if (handlers.write_text_file) {
        p.on_request(methods::client::fs_write_text_file, std::move(handlers.write_text_file));
    }
    if (handlers.terminal_create) {
        p.on_request(methods::client::terminal_create, std::move(handlers.terminal_create));
    }
    if (handlers.terminal_output) {
        p.on_request(methods::client::terminal_output, std::move(handlers.terminal_output));
    }
    if (handlers.terminal_release) {
        p.on_request(methods::client::terminal_release, std::move(handlers.terminal_release));
    }
    if (handlers.terminal_wait_for_exit) {
        p.on_request(methods::client::terminal_wait_for_exit,
                     std::move(handlers.terminal_wait_for_exit));
    }
    if (handlers.terminal_kill) {
        p.on_request(methods::client::terminal_kill, std::move(handlers.terminal_kill));
    }
    if (handlers.elicitation_create) {
        p.on_request(methods::client::elicitation_create, std::move(handlers.elicitation_create));
    }
    if (handlers.elicitation_complete) {
        p.on_notification(methods::client::elicitation_complete,
                          std::move(handlers.elicitation_complete));
    }
}

} // namespace detail

// --- PermissionResponder --------------------------------------------------------------------

PermissionResponder::PermissionResponder(std::shared_ptr<detail::PermissionCore> core) noexcept
    : core_(std::move(core)) {}

PermissionResponder& PermissionResponder::operator=(PermissionResponder&& other) noexcept {
    if (this != &other) {
        try {
            cancel();
        } catch (...) { // NOLINT(bugprone-empty-catch): atribuição por movimento é noexcept
        }
        core_ = std::move(other.core_);
    }
    return *this;
}

PermissionResponder::~PermissionResponder() {
    try {
        cancel();   // ADR-0012: abandono responde cancelled
    } catch (...) { // NOLINT(bugprone-empty-catch): destrutor não lança
    }
}

void PermissionResponder::select(schema::PermissionOptionId option) {
    if (core_) {
        core_->respond(schema::SelectedPermissionOutcome{.option_id = std::move(option),
                                                         .meta = std::nullopt});
    }
}

void PermissionResponder::cancel() {
    if (core_) {
        core_->respond(schema::RequestPermissionOutcomeCancelled{});
    }
}

void PermissionResponder::on_cancel(core::Callback<void()> fn) {
    if (!core_) {
        return;
    }
    if (core_->cancel_signalled) {
        (*core_->executor)(std::move(fn));
    } else {
        core_->on_cancel = std::move(fn);
    }
}

bool PermissionResponder::completed() const noexcept {
    return !core_ || core_->responder.completed();
}

// --- Connector ------------------------------------------------------------------------------

Connector::Connector(std::unique_ptr<transport::Transport> transport, Handlers handlers,
                     Options options)
    : state_(std::make_shared<detail::ClientState>(std::move(transport), std::move(handlers),
                                                   std::move(options))) {
    state_->register_handlers();
}

Connector& Connector::operator=(Connector&& other) noexcept {
    if (this != &other) {
        if (state_ && !state_->initialized) {
            state_->peer->close();
        }
        state_ = std::move(other.state_);
        started_ = other.started_;
    }
    return *this;
}

Connector::~Connector() {
    // Sem a Connection entregue, ninguém mais fecharia a conexão: o initialize pendente segura o
    // estado e formaria um ciclo.
    if (state_ && !state_->initialized) {
        state_->peer->close();
    }
}

void Connector::close() noexcept {
    if (state_) {
        state_->peer->close();
    }
}

const schema::ClientCapabilities& Connector::capabilities() const noexcept {
    return state_->capabilities;
}

void Connector::initialize(schema::Implementation client_info,
                           core::Callback<void(core::Result<Connection>)> done) {
    if (!state_) {
        return;
    }
    if (started_) {
        fail_later(state_->executor, std::move(done),
                   core::Error{.kind = core::ErrorKind::invalid_state,
                               .message = "initialize já foi chamado",
                               .code = std::nullopt,
                               .data = std::nullopt});
        return;
    }
    started_ = true;
    state_->peer->start();
    schema::InitializeRequest request{.protocol_version = 1,
                                      .client_capabilities = state_->capabilities,
                                      .client_info = std::move(client_info),
                                      .meta = std::nullopt};
    // O callback segura o estado até concluir: a posse passa do Connector para a Connection.
    state_->peer->call(methods::agent::initialize, request,
                       [state = state_, done = std::move(done)](
                           core::Result<schema::InitializeResponse> response) mutable {
                           if (!response) {
                               state->peer->close();
                               done(std::unexpected(std::move(response.error())));
                               return;
                           }
                           if (response->protocol_version != 1) {
                               state->peer->close();
                               done(std::unexpected(core::Error{
                                   .kind = core::ErrorKind::unsupported,
                                   .message = "versão de protocolo não suportada: "
                                              + std::to_string(response->protocol_version),
                                   .code = std::nullopt,
                                   .data = std::nullopt}));
                               return;
                           }
                           state->initialized = true;
                           state->agent_capabilities =
                               response->agent_capabilities.value_or(schema::AgentCapabilities{});
                           state->auth_methods =
                               response->auth_methods.value_or(std::vector<schema::AuthMethod>{});
                           state->init = std::move(*response);
                           done(Connection{std::move(state)});
                       });
}

// --- Connection -----------------------------------------------------------------------------

Connection::Connection(std::shared_ptr<detail::ClientState> state) noexcept
    : state_(std::move(state)) {}

Connection& Connection::operator=(Connection&& other) noexcept {
    if (this != &other) {
        close();
        state_ = std::move(other.state_);
    }
    return *this;
}

Connection::~Connection() {
    close();
}

const schema::AgentCapabilities& Connection::agent_capabilities() const noexcept {
    return state_->agent_capabilities;
}

schema::ProtocolVersion Connection::protocol_version() const noexcept {
    return state_->init.protocol_version;
}

const std::vector<schema::AuthMethod>& Connection::auth_methods() const noexcept {
    return state_->auth_methods;
}

const std::optional<schema::Implementation>& Connection::agent_info() const noexcept {
    return state_->init.agent_info;
}

void Connection::authenticate(schema::AuthMethodId method,
                              core::Callback<void(core::Result<void>)> done) {
    state_->peer->call(
        methods::agent::authenticate,
        schema::AuthenticateRequest{.method_id = std::move(method), .meta = std::nullopt},
        [done = std::move(done)](core::Result<schema::AuthenticateResponse> response) mutable {
            done(response ? core::Result<void>{} : std::unexpected(std::move(response.error())));
        });
}

void Connection::logout(core::Callback<void(core::Result<void>)> done) {
    const auto& auth = state_->agent_capabilities.auth;
    if (!auth || !auth->logout) {
        fail_later(state_->executor, std::move(done), unsupported("auth.logout"));
        return;
    }
    state_->peer->call(
        methods::agent::logout, schema::LogoutRequest{},
        [done = std::move(done)](core::Result<schema::LogoutResponse> response) mutable {
            done(response ? core::Result<void>{} : std::unexpected(std::move(response.error())));
        });
}

void Connection::new_session(schema::NewSessionRequest request,
                             core::Callback<void(core::Result<Session>)> done) {
    if (auto error = check_mcp(state_->agent_capabilities, request.mcp_servers)) {
        fail_later(state_->executor, std::move(done), std::move(*error));
        return;
    }
    state_->peer->call(methods::agent::session_new, request,
                       [weak = std::weak_ptr<detail::ClientState>(state_), done = std::move(done)](
                           core::Result<schema::NewSessionResponse> response) mutable {
                           if (!response) {
                               done(std::unexpected(std::move(response.error())));
                               return;
                           }
                           auto state = weak.lock();
                           if (!state) {
                               done(std::unexpected(closed_error()));
                               return;
                           }
                           auto core = state->make_session(response->session_id);
                           fill_session(core->state, response->modes, response->config_options);
                           done(Session{std::move(core)});
                       });
}

namespace {

// load e resume: a sessão é registrada antes do envio, para receber a reprodução do histórico.
template <class Request, class Response>
void open_existing(const std::shared_ptr<detail::ClientState>& state,
                   rpc::Method<Request, Response> method, Request request,
                   core::Callback<void(core::Result<Session>)> done) {
    auto core = state->make_session(request.session_id);
    state->peer->call(method, request,
                      [weak = std::weak_ptr<detail::ClientState>(state), core,
                       done = std::move(done)](core::Result<Response> response) mutable {
                          if (!response) {
                              if (auto client = weak.lock()) {
                                  const auto it = client->sessions.find(core->id.value());
                                  if (it != client->sessions.end() && it->second.lock() == core) {
                                      client->sessions.erase(it);
                                  }
                              }
                              done(std::unexpected(std::move(response.error())));
                              return;
                          }
                          fill_session(core->state, response->modes, response->config_options);
                          done(Session{std::move(core)});
                      });
}

} // namespace

void Connection::load_session(schema::LoadSessionRequest request,
                              core::Callback<void(core::Result<Session>)> done) {
    if (!state_->agent_capabilities.load_session.value_or(false)) {
        fail_later(state_->executor, std::move(done), unsupported("loadSession"));
        return;
    }
    if (auto error = check_mcp(state_->agent_capabilities, request.mcp_servers)) {
        fail_later(state_->executor, std::move(done), std::move(*error));
        return;
    }
    open_existing(state_, methods::agent::session_load, std::move(request), std::move(done));
}

void Connection::resume_session(schema::ResumeSessionRequest request,
                                core::Callback<void(core::Result<Session>)> done) {
    if (!session_caps(state_->agent_capabilities).resume) {
        fail_later(state_->executor, std::move(done), unsupported("sessionCapabilities.resume"));
        return;
    }
    if (request.mcp_servers) {
        if (auto error = check_mcp(state_->agent_capabilities, *request.mcp_servers)) {
            fail_later(state_->executor, std::move(done), std::move(*error));
            return;
        }
    }
    open_existing(state_, methods::agent::session_resume, std::move(request), std::move(done));
}

void Connection::list_sessions(
    schema::ListSessionsRequest request,
    core::Callback<void(core::Result<schema::ListSessionsResponse>)> done) {
    if (!session_caps(state_->agent_capabilities).list) {
        fail_later(state_->executor, std::move(done), unsupported("sessionCapabilities.list"));
        return;
    }
    state_->peer->call(methods::agent::session_list, request, std::move(done));
}

void Connection::close_session(schema::SessionId session,
                               core::Callback<void(core::Result<void>)> done) {
    if (!session_caps(state_->agent_capabilities).close) {
        fail_later(state_->executor, std::move(done), unsupported("sessionCapabilities.close"));
        return;
    }
    state_->peer->call(
        methods::agent::session_close,
        schema::CloseSessionRequest{.session_id = std::move(session), .meta = std::nullopt},
        [done = std::move(done)](core::Result<schema::CloseSessionResponse> response) mutable {
            done(response ? core::Result<void>{} : std::unexpected(std::move(response.error())));
        });
}

void Connection::delete_session(schema::SessionId session,
                                core::Callback<void(core::Result<void>)> done) {
    if (!session_caps(state_->agent_capabilities).delete_session) {
        fail_later(state_->executor, std::move(done), unsupported("sessionCapabilities.delete"));
        return;
    }
    state_->peer->call(
        methods::agent::session_delete,
        schema::DeleteSessionRequest{.session_id = std::move(session), .meta = std::nullopt},
        [done = std::move(done)](core::Result<schema::DeleteSessionResponse> response) mutable {
            done(response ? core::Result<void>{} : std::unexpected(std::move(response.error())));
        });
}

rpc::Peer& Connection::peer() noexcept {
    return *state_->peer;
}

void Connection::on_closed(core::Callback<void(core::Error)> fn) {
    state_->peer->on_closed(std::move(fn));
}

void Connection::close() noexcept {
    if (state_) {
        state_->peer->close();
    }
}

bool Connection::is_open() const noexcept {
    return state_ && state_->peer->is_open();
}

// --- Session --------------------------------------------------------------------------------

Session::Session(std::shared_ptr<detail::SessionCore> core) noexcept : core_(std::move(core)) {}

const schema::SessionId& Session::id() const noexcept {
    return core_->id;
}

const SessionState& Session::state() const noexcept {
    return core_->state;
}

void Session::on_update(
    core::Callback<void(const schema::SessionUpdate&, const SessionState&)> fn) {
    core_->on_update = std::move(fn);
    ++core_->on_update_generation;
}

PromptHandle Session::prompt(std::vector<schema::ContentBlock> content,
                             core::Callback<void(core::Result<schema::PromptResponse>)> done) {
    auto client = core_->client.lock();
    if (!client || !client->peer->is_open()) {
        fail_later(core_->executor, std::move(done), closed_error());
        return {};
    }
    if (core_->state.turn.active) {
        fail_later(core_->executor, std::move(done),
                   core::Error{.kind = core::ErrorKind::invalid_state,
                               .message = "a sessão já tem um turno ativo",
                               .code = std::nullopt,
                               .data = std::nullopt});
        return {};
    }
    if (auto error = check_prompt(client->agent_capabilities, content)) {
        fail_later(core_->executor, std::move(done), std::move(*error));
        return {};
    }
    const std::uint64_t generation = core_->state.turn.generation + 1;
    core_->state = client::apply(std::move(core_->state), LocalEvent{TurnStarted{generation}});
    client->peer->call(
        methods::agent::session_prompt,
        schema::PromptRequest{
            .session_id = core_->id, .prompt = std::move(content), .meta = std::nullopt},
        [weak = std::weak_ptr<detail::SessionCore>(core_), generation,
         done = std::move(done)](core::Result<schema::PromptResponse> response) mutable {
            if (auto core = weak.lock()) {
                std::optional<schema::StopReason> stop;
                if (response) {
                    stop = response->stop_reason;
                }
                core->state = client::apply(
                    std::move(core->state),
                    LocalEvent{TurnEnded{.generation = generation, .stop_reason = stop}});
                core->permissions.clear();
            }
            done(std::move(response));
        });
    return PromptHandle{core_, generation};
}

void Session::set_mode(schema::SessionModeId mode, core::Callback<void(core::Result<void>)> done) {
    auto client = core_->client.lock();
    if (!client) {
        fail_later(core_->executor, std::move(done), closed_error());
        return;
    }
    client->peer->call(
        methods::agent::session_set_mode,
        schema::SetSessionModeRequest{
            .session_id = core_->id, .mode_id = std::move(mode), .meta = std::nullopt},
        [done = std::move(done)](core::Result<schema::SetSessionModeResponse> response) mutable {
            done(response ? core::Result<void>{} : std::unexpected(std::move(response.error())));
        });
}

void Session::set_config_option(
    schema::SetSessionConfigOptionRequest request,
    core::Callback<void(core::Result<schema::SetSessionConfigOptionResponse>)> done) {
    auto client = core_->client.lock();
    if (!client) {
        fail_later(core_->executor, std::move(done), closed_error());
        return;
    }
    request.session_id = core_->id;
    client->peer->call(methods::agent::session_set_config_option, request,
                       [weak = std::weak_ptr<detail::SessionCore>(core_), done = std::move(done)](
                           core::Result<schema::SetSessionConfigOptionResponse> response) mutable {
                           if (response) {
                               if (auto core = weak.lock()) {
                                   core->state.config_options = response->config_options;
                               }
                           }
                           done(std::move(response));
                       });
}

// --- PromptHandle ---------------------------------------------------------------------------

PromptHandle::PromptHandle(std::weak_ptr<detail::SessionCore> session,
                           std::uint64_t generation) noexcept
    : session_(std::move(session)), generation_(generation) {}

bool PromptHandle::active() const noexcept {
    auto core = session_.lock();
    return core && core->state.turn.active && core->state.turn.generation == generation_;
}

void PromptHandle::cancel() {
    auto core = session_.lock();
    if (!core || !core->state.turn.active || core->state.turn.generation != generation_
        || core->state.turn.cancel_requested) {
        return;
    }
    if (auto client = core->client.lock()) {
        if (auto sent = client->peer->notify(
                methods::agent::session_cancel,
                schema::CancelNotification{.session_id = core->id, .meta = std::nullopt});
            !sent) {
            client->note("session/cancel não enviado: conexão indisponível");
        }
    }
    // REQ-ACP-6: no v1, é o cliente que conclui as permissões pendentes da sessão.
    auto permissions = std::move(core->permissions);
    core->permissions.clear();
    for (const auto& weak : permissions) {
        if (auto permission = weak.lock(); permission && !permission->responder.completed()) {
            permission->respond(schema::RequestPermissionOutcomeCancelled{});
            permission->signal_cancel(true);
        }
    }
    core->state = client::apply(std::move(core->state), LocalEvent{CancelRequested{generation_}});
}

} // namespace acp::client
