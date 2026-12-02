#pragma once

// Estado compartilhado do cliente (padrão P4). Connection, Session, PromptHandle e
// PermissionResponder são fachadas sobre estes objetos.

#include "acp/client/handlers.hpp"
#include "acp/client/session_state.hpp"
#include "acp/core/callback.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/schema/schema.hpp"
#include "acp/transport/transport.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace acp::client::detail {

class ClientState;

using SharedExecutor = std::shared_ptr<core::Executor>;

struct PermissionCore {
    std::weak_ptr<ClientState> client;
    SharedExecutor executor;
    rpc::Responder<schema::RequestPermissionResponse> responder;
    core::Callback<void()> on_cancel;
    bool cancel_signalled = false;

    void respond(schema::RequestPermissionOutcome outcome);
    /// Dispara on_cancel uma vez; `deferred` passa pelo executor (chamada do usuário).
    void signal_cancel(bool deferred);
};

class SessionCore {
public:
    std::weak_ptr<ClientState> client;
    SharedExecutor executor;
    schema::SessionId id;
    SessionState state;
    core::Callback<void(const schema::SessionUpdate&, const SessionState&)> on_update;
    /// Muda a cada troca de `on_update`, para route_update saber se o callback se trocou.
    std::uint64_t on_update_generation = 0;
    std::vector<std::weak_ptr<PermissionCore>> permissions;
};

class ClientState : public std::enable_shared_from_this<ClientState> {
public:
    ClientState(std::unique_ptr<transport::Transport> transport, Handlers handlers,
                Options options);

    /// Registra os handlers no Peer; exige o shared_ptr pronto.
    void register_handlers();

    void post(core::Callback<void()> task);
    void note(std::string_view detail) noexcept;

    std::shared_ptr<SessionCore> make_session(const schema::SessionId& id);
    void route_update(schema::SessionNotification notification);

    SharedExecutor executor;
    std::shared_ptr<rpc::Tracer> tracer;
    std::unique_ptr<rpc::Peer> peer;
    Handlers handlers;
    schema::ClientCapabilities capabilities;
    bool initialized = false;
    schema::InitializeResponse init;
    schema::AgentCapabilities agent_capabilities;
    std::vector<schema::AuthMethod> auth_methods;
    std::map<std::string, std::weak_ptr<SessionCore>> sessions;
};

} // namespace acp::client::detail
